/* 
   Graphics library for GGI. Mode management.

   Copyright (C) 1997 Jason McMullan [jmcc@ggi-project.org]

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include "ggi-dl.h"
#include "Xvisual.h"

int GGIsetorigin(ggi_visual *vis,int x,int y)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	ggi_mode *mode=LIBGGI_MODE(vis);

	if ( x<0 || x> mode->virt.x-mode->visible.x ||
	     y<0 || y> mode->virt.y-xhook->ysplit )
	     return -EINVAL;

	xhook->xoff=x;
	xhook->yoff=y;
	
	return 0;
}

static int _GGIdoflush(struct Xhooks *xhook)
{
	
	if (xhook->XLibLock++!=0) 
		{xhook->XLibLock--;return -EAGAIN;}	/* FIXME use spinlocks here !*/

	if (xhook->cmap && xhook->cmap_first<xhook->cmap_last) {

		int x;
		XColor xcol;
	       	for(x=xhook->cmap_first;x<xhook->cmap_last;x++)
       		{
       			xcol.red  =xhook->colormap[x].r;
	       		xcol.green=xhook->colormap[x].g;
       			xcol.blue =xhook->colormap[x].b;
       			xcol.pixel=x;
	       		xcol.flags= DoRed | DoGreen | DoBlue ;
       			XStoreColor(xhook->display, xhook->cmap,&xcol);
	       	}
		xhook->cmap_first=256;
		xhook->cmap_last=0;
		XSetWindowColormap(xhook->display, xhook->window, xhook->cmap);
	}

#ifndef NO_SHM
	if (xhook->have_shm)
	{
		XShmPutImage(xhook->display, xhook->window, xhook->gc,
			  xhook->ximage, 
			  xhook->xoff, xhook->yoff, /* panning ! */
			  0, 0,
			  xhook->viswidth,
			  xhook->ysplit, 0);

		if (xhook->ysplit<xhook->visheight)
			XShmPutImage(xhook->display, xhook->window, xhook->gc,
				  xhook->ximage, 
				  0, 0,
				  0, xhook->ysplit,
				  xhook->viswidth,
				  xhook->visheight-xhook->ysplit, 0);
	} else 
#endif
		{

		XPutImage(xhook->display, xhook->window, xhook->gc,
			  xhook->ximage, 
			  xhook->xoff, xhook->yoff, /* panning ! */
			  0, 0,
			  xhook->viswidth, 
			  xhook->ysplit);

		if (xhook->ysplit<xhook->visheight)
			XPutImage(xhook->display, xhook->window, xhook->gc,
				  xhook->ximage, 
				  0, 0,
				  0, xhook->ysplit, /* panning ! */
				  xhook->viswidth, 
				  xhook->visheight-xhook->ysplit);
	}

	XSync(xhook->display,0);
	xhook->XLibLock--;	/* FIXME Spinlocks ... */

	return 0;
}

#include "../common/mansync.inc"

#ifdef MANSYNC_CHILD
int GGIflush(ggi_visual *vis)
{
	if (!XLIB_PRIV(vis)->ximage) return -1;
	
	if (MANSYNC_ISASYNC && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		if (!mansync_hook_with_a_clashpreventing_name.nrsync) {
			_mansync_start(vis);
			DPRINT("_mansync_start() called!\n");
		} else
			MANSYNC_ISASYNC = 0;
		mansync_hook_with_a_clashpreventing_name.nrsync++;
	} else if (!MANSYNC_ISASYNC && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		mansync_hook_with_a_clashpreventing_name.nrsync--;
		if (!mansync_hook_with_a_clashpreventing_name.nrsync)
			_mansync_stop(vis);
		else
			MANSYNC_ISASYNC = 1;
	}
	
	return _GGIdoflush(XLIB_PRIV(vis));
}
#else
int GGIflush(ggi_visual *vis)
{
	if (MANSYNC_ISASYNC && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))
		_mansync_start(vis);
	
	else if (!MANSYNC_ISASYNC && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))
		_mansync_stop(vis);
	
	return MANSYNC_ISASYNC;
}
#endif /* MANSYNC_CHILD */

#ifndef NO_SHM
/* Hack to fall back when shm is not working. */
static int	shmerror;
static int	(*oldshmerrorhandler) (Display *, XErrorEvent *);

static int shmerrorhandler (Display * disp, XErrorEvent * event)
{
	if (event->error_code == BadAccess)
		shmerror=1;
	else
		(*oldshmerrorhandler) (disp, event);
	return 0;
}
#endif

#define GGI_X_TARGET
#include "../X_common/mode.inc"
