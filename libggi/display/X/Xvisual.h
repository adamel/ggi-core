/* $Id$
***************************************************************************

   Display-X: data

   Copyright (C) 1997 Andreas Beck      [becka@ggi-project.org]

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

***************************************************************************
*/

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>

#if defined(__CYGWIN32__) || defined (_AIX) || defined(__MINGW32__)
#define NO_SHM
#endif

#ifndef NO_SHM
#include <sys/ipc.h>
#include <sys/shm.h>
#include <X11/extensions/XShm.h>
#endif

#if defined(__osf__) && !defined(XShmQueryExtension)
extern int XShmQueryExtension(Display *);
#endif

#include <ggi/internal/ggi-dl.h>
#include "../mansync/mansync.h"

struct Xhooks { 
	Display *display;
	int     screen;
	Window  window;
	XImage *ximage;      /* Current frame */
	XImage *ximage_list[8]; /* List of frames */
	GC      gc;
	Colormap cmap;
	int     cmap_first,cmap_last;
	int     xoff,yoff;   /* We can pan, too */
	int     ysplit;      /* Emulating Splitline ;-) */
	int     XLibLock;    /* SpinLock would probably be more secure, but ... */
	int     nocols;      /* Number of colors in the colormap */
	int     viswidth, visheight;
	int     relptr;
	unsigned int relptr_keymask;
	sint32  oldmousex;
	sint32  oldmousey;
	short   red_shift;
	short   green_shift;
	short   blue_shift;
#ifndef NO_SHM
	XShmSegmentInfo shminfo[8];               /* Segment info.  */
	int     have_shm;
	int	shmerror;
	int	(*oldshmerrorhandler) (Display *, XErrorEvent *);
#endif
	_ggi_opmansync *opmansync;
};

#define XLIB_PRIV(vis) ((struct Xhooks *)LIBGGI_PRIVATE(vis))

void _GGIfreedbs(ggi_visual *, struct Xhooks *);


#define MANSYNC_init(vis)   XLIB_PRIV(vis)->opmansync->init(vis)
#define MANSYNC_deinit(vis) XLIB_PRIV(vis)->opmansync->deinit(vis)
#define MANSYNC_start(vis)  XLIB_PRIV(vis)->opmansync->start(vis)
#define MANSYNC_stop(vis)   XLIB_PRIV(vis)->opmansync->stop(vis)
#define MANSYNC_ignore(vis) XLIB_PRIV(vis)->opmansync->ignore(vis)
#define MANSYNC_cont(vis)   XLIB_PRIV(vis)->opmansync->cont(vis)

#define RELPTR_KEYS { XK_Control_L, XK_Alt_L, 'm' }
#define RELPTR_KEYINUSE (1 | (1<<1) | (1<<2))
#define RELPTR_NUMKEYS  3
