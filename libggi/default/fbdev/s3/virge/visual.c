/* $Id$
******************************************************************************

   LibGGI - ViRGE acceleration for fbdev target

   Copyright (C) 1999 Jos Hulzink       [josh@stack.nl]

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
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include "virge.h"

/* The default LibGGI font */
#include <ggi/internal/font/8x8>


static int virge_acquire(ggi_resource *res, uint32 actype)
{
	return 0;
}

static int virge_release(ggi_resource *res)
{
	return 0;
}

static int
virge_idleaccel(ggi_visual *vis)
{
	return 0;
}


int GGIdlinit(ggi_visual *vis, const char *args, void *argptr)
{
	struct fbdev_hook  *fbdevpriv = FBDEV_PRIV(vis);
	unsigned long usedmemend;
	int fontlen;
	int pixbytes;
	int i;

        fd = LIBGGI_FD(vis);
        
	GGIDPRINT_MISC("s3-virge: Init Accel");

	if (GT_SIZE(LIBGGI_GT(vis)) % 8 != 0 ||
	    GT_SIZE(LIBGGI_GT(vis)) > 32 ||
	    GT_SIZE(LIBGGI_GT(vis)) < 8) &&
	    GT_SIZE(LIBGGI_GT(vis)) != 15) {
		/* Unsupported mode */
		GGIDPRINT_MISC("s3-virge: Accellerator: Mode not supported");
		return GGI_DL_ERROR;
	}
	
	pixbytes = GT_SIZE(LIBGGI_GT(vis)) / 8;

	GGIDPRINT_MISC("s3-virge: Mapped MMIO region at %p\n",
		       fbdevpriv->mmioaddr);

	/* Set up DirectBuffers */
	for (i=0; i < LIBGGI_MODE(vis)->frames; i++) {
		ggi_directbuffer *buf = LIBGGI_APPBUFS(vis)[i];
		ggi_resource *res;
		
		res = malloc(sizeof(ggi_resource));
		if (res == NULL) {
			GGIdlcleanup(vis);
			return GGI_DL_ERROR;
		}
		buf->resource = res;
		buf->resource->acquire = virge_acquire;
		buf->resource->release = virge_release;
		buf->resource->self = buf;
		buf->resource->priv = vis;
		buf->resource->count = 0;
		buf->resource->curactype = 0;
	}

	fbdevpriv->idleaccel = virge_idleaccel;

	if (0/*I have enough memory */) {
	  /* Fastput: Characters are copied to vidmem once, and copied
	     onscreen. Needs memory management first. */
/*	  vis->opdraw->putc = GGI_virge_fastputc;
	  vis->opdraw->puts = GGI_virge_fastputs;
*/	} else {
	  /* If not enough videomemory is available, we need to copy
	     each character CPU->Video */
/*	  vis->opdraw->putc = GGI_virge_putc;
	  vis->opdraw->puts = GGI_virge_puts;
*/	}

/*
 *	vis->opdraw->getcharsize= GGI_virge_getcharsize;
 *	vis->opdraw->drawhline = GGI_virge_drawhline;
 *	vis->opdraw->drawvline = GGI_virge_drawvline;
 */	vis->opdraw->drawline = GGI_virge_drawline;
 	vis->opdraw->drawbox = GGI_virge_drawbox;
 
	vis->opdraw->copybox = GGI_virge_copybox;
	vis->opdraw->fillscreen = GGI_virge_fillscreen;

	return GGI_DL_OPDRAW;
}


int GGIdlcleanup(ggi_visual *vis)
{
  close (fd);
}

#include <ggi/internal/ggidlinit.h>
