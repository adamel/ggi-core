/* $Id$
******************************************************************************

   fdselect inputlib - send information when filedescriptors become ready

   Copyright (C) 1999 Alexander Peuchert	[peuc@comnets.rwth-aachen.de]
   Copyright (C) 1999 Andreas Beck		[becka@ggi-project.org]
   Copyright (C) 2006 Peter Rosin		[peda@lysator.liu.se]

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

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "config.h"
#include <ggi/gg.h>
#include <ggi/gii-module.h>
#include <ggi/internal/gii_debug.h>

static const char* driver  = "input-fdselect";
static const char* version = "0.1.0";

#define FD_OPTIONS  3

static gg_option fd_options[] =
{
	{ "read",   "" },
	{ "write",  "" },
	{ "except", "" }
};

typedef struct fd_hook
{
	int      maxread,maxwrite,maxexcept;
	fd_set   readfds,writefds,exceptfds;
	int      maxfd;
	uint32_t origin;
	uint32_t nerve;
} fd_priv;

#define FD_PRIV(src)  ((fd_priv *) src->priv)

/* ---------------------------------------------------------------------- */

static int
GII_fd_poll(struct gii_source *src)
{
	fd_priv	*priv = FD_PRIV(src);
	gii_event ev;

	DPRINT_EVENTS("poll(%p);\n",src);

	if (!priv->nerve)
		return GGI_OK;

	/* at least one of the fds is readable -> send information event */

	giiEventBlank(&ev, sizeof(gii_cmd_nodata_event));

	ev.any.size=sizeof(gii_cmd_nodata_event);
	ev.any.type=evInformation;
	ev.any.origin=priv->origin;
	ev.cmd.code   = GII_CMDFLAG_PRIVATE;
	/* fixme - be more precise ! */
	giiPostEvent(src, &ev);

	return GGI_OK;
}


static void
GII_fd_close(struct gii_source *src)
{
	fd_priv *priv = FD_PRIV(src);

	free(priv);

	DPRINT_MISC("closed\n");

	return;
}


static struct gii_cmddata_devinfo devinfo =
{
	"File descriptor input",	/* long device name */
	GII_VENDOR_GGI_PROJECT,
	GII_PRODUCT_GGI_PROJECT,
	emInformation,	                /* can_generate */
	0,				/* no registers */
	0,				/* no buttons */
	0				/* no valuators */
};

#define SKIPNONNUM(str)	while(!isdigit((uint8_t)(*str)) && (*str) != '\0'){str++;}
static int
dosetup(struct gii_source *src, int mode, uint32_t *nerve,
	const char *result, fd_set *fdset, int *maxfd)
{
	SKIPNONNUM(result);

	while (*result != '\0') {
		int curfd;
		char *remain;
		
		curfd = strtol(result, &remain, 0);
		if (remain == result) {
			/* Parse error */
			return GGI_ENOMATCH;
		}

		FD_SET(curfd,fdset);
		if (curfd+1 > *maxfd) *maxfd = curfd+1;

		giiSetNerveFD(src, nerve, curfd, mode);

		result = remain;
		SKIPNONNUM(result);
	}

	return 0;
}


EXPORTFUNC int
GIIdl_fdselect(struct gii_source *src,
	       const char *target,
	       const char *args,
	       void *argptr);

int
GIIdl_fdselect(struct gii_source *src,
	       const char *target,
	       const char *args,
	       void *argptr)
{
	fd_priv *priv;

	DPRINT_MISC("starting. (args=\"%s\",argptr=%p)\n",
		    args, argptr);
	
	src->module.name = driver;
	src->module.version = version;

	/* handle args */
	if (args) {
		args = ggParseOptions(args, fd_options, FD_OPTIONS);
		if (args == NULL) {
			fprintf(stderr, "input-fdselect: error in arguments.\n");
			return GGI_EARGINVAL;
		}
	}

	/* allocate private stuff */
	if ((priv = malloc(sizeof(fd_priv))) == NULL) {
		return GGI_ENOMEM;
	}
	
	if ((priv->origin = giiAddDevice(src, &devinfo, NULL)) == 0) {
		free(priv);
		return GGI_ENOMEM;
	}

	priv->maxread = priv->maxwrite = priv->maxexcept = priv->maxfd = 0;
        FD_ZERO(&priv->readfds);
        FD_ZERO(&priv->writefds);
        FD_ZERO(&priv->exceptfds);

	if (dosetup(src, GII_NERVE_FD_READ, &priv->nerve,
		fd_options[0].result, &priv->readfds, &priv->maxread))
	{
		DPRINT_MISC("error parsing -read arguments\n");
	}
	if (priv->maxread > priv->maxfd) priv->maxfd = priv->maxread;
	if (dosetup(src, GII_NERVE_FD_WRITE, &priv->nerve,
		fd_options[1].result, &priv->writefds, &priv->maxwrite))
	{
		DPRINT_MISC("error parsing -write arguments\n");
	}
	if (priv->maxwrite > priv->maxfd) priv->maxfd = priv->maxwrite;
	if (dosetup(src, GII_NERVE_FD_EXCEPT, &priv->nerve,
		fd_options[2].result, &priv->exceptfds,&priv->maxexcept))
	{
		DPRINT_MISC("error parsing -except arguments\n");
	}
	if (priv->maxexcept > priv->maxfd) priv->maxfd = priv->maxexcept;

	if (priv->maxfd < 1) {
		DPRINT_MISC("no argument[s] given\n");
		free(priv);
		return GGI_EARGREQ;
	}

	src->priv = priv;

	src->ops.poll  = GII_fd_poll;
	src->ops.close = GII_fd_close;

	DPRINT_MISC("fully up\n");

	return 0;
}
