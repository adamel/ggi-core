/* $Id$
******************************************************************************

   Display-X: data

   Copyright (C) 1997 Andreas Beck      [becka@ggi-project.org]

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

#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#ifdef XF86MISC
#include <X11/extensions/xf86misc.h>
#endif

#ifdef HAVE_SYS_SHM_H
#define HAVE_SHM
#include <sys/shm.h>
#include <X11/extensions/XShm.h>
#endif

#if defined(__osf__)
extern int XShmQueryExtension(Display *);
#endif

#include <ggi/internal/ggi-dl.h>
#include "../mansync/mansync.h"

ggifunc_flush		GGI_X_flush;
ggifunc_getmode		GGI_X_getmode;
ggifunc_setmode		GGI_X_setmode;
ggifunc_checkmode	GGI_X_checkmode;
ggifunc_getapi 		GGI_X_getapi;
ggifunc_setflags	GGI_X_setflags;

ggifunc_eventpoll	GGI_X_eventpoll;
ggifunc_eventread	GGI_X_eventread;
ggifunc_seteventmask	GGIseteventmask;

ggifunc_setpalvec	GGI_X_setpalvec;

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

	int     nocols;      /* Number of colors in the colormap */
	int     viswidth, visheight;
	int     relptr;
	unsigned int relptr_keymask;
	sint32  oldmousex;
	sint32  oldmousey;
	short   red_shift;
	short   green_shift;
	short   blue_shift;

	/* default kbd rates: */
	int  initial_key_delay;
	int  key_delay;

	struct timeval last_tv;
	int  last_time;
	int  last_repeating;

	uint32 last_sym;
	uint32 last_label;
	uint32 last_button;

#ifdef HAVE_SHM
	XShmSegmentInfo shminfo[8];               /* Segment info.  */
	int     have_shm;
	int	shmerror;
	int	(*oldshmerrorhandler) (Display *, XErrorEvent *);
#endif

	/* Optional: To get kbd repeat rate settings: */
#ifdef XF86MISC
	XF86MiscKbdSettings kbdinfo;
#endif

	void   *XLibLock;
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
