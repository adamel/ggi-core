/* $Id$
******************************************************************************

   Graphics library for GGI. Pixels for Xlib.

   Copyright (C) 1998 Marcus Sundberg [marcus@ggi-project.org]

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

#include <unistd.h>
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <ggi/internal/ggi-dl.h>
#include "Xvisual.h"

/*******************************/
/* draw/get/put a single pixel */
/*******************************/

int GGI_Xlib_drawpixel(ggi_visual *vis,int x,int y)
{
	XDrawPoint(XLIB_PRIV(vis)->display,
			   XLIB_PRIV(vis)->window,
			   XLIB_PRIV(vis)->gc,
			   x, y); 

	XLIB_DOSYNC(vis);
	return 0;
}

int GGI_Xlib_putpixel(ggi_visual *vis,int x,int y,ggi_pixel col)
{ 
	XSetForeground(XLIB_PRIV(vis)->display,
				   XLIB_PRIV(vis)->tempgc,
				   col);
	XDrawPoint(XLIB_PRIV(vis)->display,
			   XLIB_PRIV(vis)->window,
			   XLIB_PRIV(vis)->tempgc,
			   x, y);

	XLIB_DOSYNC(vis);
	return 0;
}

/* Hack to fall back when shm is not working. */
static int	geterror = -1;

static int errorhandler (Display * disp, XErrorEvent * event)
{
	if (event->error_code == BadMatch)
		geterror = 1;
	return 0;
}

int GGI_Xlib_getpixel(ggi_visual *vis,int x,int y,ggi_uint *pixel)
{
	int ret = 0;
	XImage *ximg;
	int	(*olderrorhandler) (Display *, XErrorEvent *);
	
	XLIB_DOSYNC(vis);

	/* FIXME: This is a nasty hack to do global locking */
	while (geterror != -1) {
		_ggi_usleep(10000);
	}
	geterror = 0;
	olderrorhandler = XSetErrorHandler(errorhandler);
		/* This will cause a BadMatch error when the window is
		   iconified or on another virtual screen... */
	ximg = XGetImage(XLIB_PRIV(vis)->display, XLIB_PRIV(vis)->window, x, y,
			  1, 1, AllPlanes, ZPixmap);
	XSetErrorHandler(olderrorhandler);
	*pixel = 0;
	if (!geterror) {
		memcpy(pixel, ximg->data, LIBGGI_PIXFMT(vis)->size/8);
		XDestroyImage(ximg);
	} else {
		ret = -1;
	}
	geterror = -1;

	return ret;
}
