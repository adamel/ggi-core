/* $Id$
******************************************************************************

   Input-file: Read events from a file saved by filter-save

   Copyright (C) 2006 Christoph Egger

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

static const char* driver  = "input-ipc";
static const char* version = "0.1.0";


static const gg_option optlist[] =
{
	{ "socket", "" },
	{ "semid", "" },
	{ "shmid", "" },
};

#define OPT_SOCKET	0
#define OPT_SEMID	1
#define	OPT_SHMID	2

#define NUM_OPTS	(sizeof(optlist)/sizeof(gg_option))

typedef struct ipc_priv {
	uint32_t         nerve;
	uint32_t         origin;

	int inputoffset;
	int writeoffset;
	int visx, visy, virtx, virty, frames, visframe, type;
	char buffer[1];	/* This index will be used "overflowing" */
} ipc_priv;

#define IPC_PRIV(inp)  ((ipc_priv *) inp->priv)

#define MEMINPMAGIC	'M'
#define INPBUFSIZE	8192

static int GII_ipc_poll(struct gii_source *src)
{
	ipc_priv *priv = src->priv;
	gii_event ev;
	int rc = GGI_OK;
	
	DPRINT_EVENTS("GII_ipc_poll(%p) called\n", src);
	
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

#if 0
static void GII_file_close(struct gii_source *src)
{
	ipc_priv *priv = src->priv;
	
	DPRINT_LIBS("GII_file_close(%p) called\n", src);
	
	fflush(priv->fil);
	
	switch (priv->type) {
	case FIL:
		fclose(priv->fil);
		break;
	case PIPE:
		pclose(priv->fil);
		break;
	default: 
		break;
	}
	free(priv);

	DPRINT_LIBS("GII_file_close done\n");
}
#endif


static struct gii_cmddata_devinfo devinfo =
{
	"IPC",				/* device name */
	
	GII_VENDOR_GGI_PROJECT,
	GII_PRODUCT_GGI_PROJECT,
	
	emAll,				/* all event types */
	
	1,
	
	~(0U),				/* all valuators */	
	~(0U),				/* all buttons */

};

EXPORTFUNC int GIIdl_ipc(struct gii_source *src,
			  const char * target,
			  const char *args,
			  void *argptr);

int GIIdl_ipc(struct gii_source *src,
	       const char * target,
	       const char *args,
	       void *argptr)
{
	ipc_priv *priv;
	gg_option options[NUM_OPTS];

	DPRINT_LIBS("GIIdl_file(%p, \"%s\", \"%s\", %p) called\n", src,
		    target,
		    args ? args : "",
		    argptr);

	src->module.name = driver;
	src->module.version = version;
	
	/* handle args */
	memcpy(options, optlist, sizeof(options));


	priv = malloc(sizeof(ipc_priv));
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
	src->ops.poll = GII_ipc_poll;
	
	if (giiSetNerveTick(src, &priv->nerve, 0) < 0) {
		DPRINT_EVENTS("could not register my nerve\n");
#if 0
		GII_file_close(src);
#endif
		return GGI_ENODEVICE;
	}
	
	DPRINT_LIBS("input-ipc fully up\n");

	return 0;
}
