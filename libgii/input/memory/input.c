/* $Id$
******************************************************************************

   Input-memory: 

   Copyright (C) 2007 Christoph Egger

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include "config.h"

#include <ggi/gg.h>
#include <ggi/gii-module.h>
#include <ggi/internal/gg_replace.h>
#include <ggi/internal/gii_debug.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static const char* driver  = "input-memory";
static const char* version = "0.1.0";


static const gg_option optlist[] =
{
	{ "keyfile", "" },
	{ "shmid", "" },
};

#define OPT_KEYFILE	0
#define	OPT_SHMID	1

#define NUM_OPTS	(sizeof(optlist)/sizeof(gg_option))


#define INPBUFSIZE	8192
#define MEMINPMAGIC	'M'

#ifdef HAVE_SYS_SHM_H

#define HAVE_SHM
#include <sys/shm.h>

#elif defined(HAVE_WINDOWS_H)

#define HAVE_SHM

/* Very rudimentary mapping from unix shm api to win32 file mapping api */

#include <windows.h>

#define shmget(key, size, shmflg)	\
	(int)CreateFileMapping(		\
		INVALID_HANDLE_VALUE,	\
		NULL,			\
		PAGE_READWRITE | SEC_COMMIT,	\
		0, /* size not larger than 2^32, I hope. */ \
		size,			\
		key)

#define shmat(shmid, shmaddr, shmflg)	\
	MapViewOfFile((HANDLE)shmid, FILE_MAP_WRITE, 0, 0, 0)
#define shmdt(shmaddr)			\
	UnmapViewOfFile(shmaddr)
#define shmctl(shmid, cmd, buf)		\
	CloseHandle((HANDLE)shmid)

#endif	/* HAVE_SYS_SHM_H */



enum memtype {
	MT_SHMID,	/* "shmid:%i     : map shared memory at shmid */
	MT_SHMKEYFILE,	/* "keyfile:%c%s": create and map shared mem
			   corresponding to keyfile see ftok */
};

typedef struct memory_priv {
	uint32_t         nerve;
	uint32_t         origin;

	int inputoffset;
	int writeoffset; /* We should lock access to that one... */
	char buffer[1];	/* This index will be used "overflowing" */
} memory_priv;

#define MEMORY_PRIV(inp)  ((memory_priv *) inp->priv)

#define MEMINPMAGIC	'M'
#define INPBUFSIZE	8192

static int GII_memory_poll(struct gii_source *src)
{
	memory_priv *priv = src->priv;
	gii_event ev;
	int rc = GGI_OK;
	
	DPRINT_EVENTS("GII_memory_poll(%p) called\n", src);
	
	while (priv->inputoffset != priv->writeoffset) {
		if (priv->buffer[priv->inputoffset++]
		   != MEMINPMAGIC)
		{
			DPRINT_MISC("OUT OF SYNC in shm input !\n");
			priv->inputoffset = 0;
			return GGI_OK;
		}

		memcpy(&ev, &(priv->buffer[priv->inputoffset]),
			(size_t)(priv->buffer[priv->inputoffset]));

		giiPostEvent(src, &ev);
		priv->inputoffset += ev.any.size;
		rc |= 1 << ev.any.type;
		if (priv->inputoffset >= (signed)(INPBUFSIZE - sizeof(gii_event)
		    - sizeof(priv->writeoffset) - 10))
		{
			priv->inputoffset = 0;
		}
	}

	return rc;
}

static int GII_sendevent(struct gii_source *src, gii_event *ev)
{
	memory_priv *priv = src->priv;
	size_t size = ev->any.size;

	priv->buffer[priv->writeoffset++] = MEMINPMAGIC;
	memcpy(&(priv->buffer[priv->writeoffset]), ev, size);
	priv->writeoffset += size;
	if (priv->writeoffset >= (signed)(INPBUFSIZE
		- sizeof(gii_event) - sizeof(priv->writeoffset) - 10))
	{
		priv->writeoffset = 0;
	}
	/* "break"-symbol */
	priv->buffer[priv->writeoffset] = MEMINPMAGIC - 1;

	return 0;
}

static struct gii_cmddata_devinfo devinfo =
{
	"memory",			/* device name */
	
	GII_VENDOR_GGI_PROJECT,
	GII_PRODUCT_GGI_PROJECT,
	
	emAll,				/* all event types */
	
	1,
	
	~(0U),				/* all valuators */	
	~(0U),				/* all buttons */

};

EXPORTFUNC int GIIdl_memory(struct gii_source *src,
			  const char * target,
			  const char *args,
			  void *argptr);

int GIIdl_memory(struct gii_source *src,
	       const char * target,
	       const char *args,
	       void *argptr)
{
	memory_priv *priv;
	gg_option options[NUM_OPTS];

	DPRINT_LIBS("GIIdl_file(%p, \"%s\", \"%s\", %p) called\n", src,
		    target,
		    args ? args : "",
		    argptr);

	src->module.name = driver;
	src->module.version = version;
	
	/* handle args */
	memcpy(options, optlist, sizeof(options));


	priv = malloc(sizeof(memory_priv));
	if (priv == NULL) {
		return GGI_ENOMEM;
	}

	if ((priv->origin = giiAddDevice(src,&devinfo,NULL)) == 0) {
		free(priv);
		return GGI_ENOMEM;
	}
	
	if (args == NULL || *args == '\0') {
#if 0
		priv->type = STDIN;
		priv->fil = stdin;
#endif
	} else {
		if (*args == '|') {
			DPRINT_LIBS("input-file: pipe\n");
			fflush(stdin);
#if 0
			priv->fil = popen(args+1, "rb");
			priv->type = PIPE;
#endif
		} else {
			DPRINT_LIBS("input-file: file\n");
#if 0
			priv->fil = fopen(args, "rb");
			priv->type = FIL;
#endif
		}
#if 0
		if (priv->fil == NULL) {
			free(priv);
			
			return GGI_ENODEVICE;
		}
#endif
	}
	
	src->priv = priv;
	
#if 0
	src->ops.close = GII_file_close;
#endif
	src->ops.poll = GII_memory_poll;
	src->ops.event = GII_sendevent;
	
	if (giiSetNerveTick(src, &priv->nerve, 0) < 0) {
		DPRINT_EVENTS("could not register my nerve\n");
#if 0
		GII_file_close(src);
#endif
		return GGI_ENODEVICE;
	}
	
	DPRINT_LIBS("input-memory fully up\n");

	return 0;
}
