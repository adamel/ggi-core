/* 
 *	(c) 1997 Andreas Beck becka@sunserver1.rz.uni-duesseldorf.de
 * ------------------------------------------------------------------------
 *
 *	This program is free software; you can redistribute it and/or modify
 *	it under the terms of the GNU Library General Public License as 
 *	published by the Free Software Foundation; either version 2, or 
 *	(at your option) any later version.
 * 
 *	This program is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General Public 
 *	License	along with this program; see the file COPYING.LGPL .  
 *	If not, write to the Free Software Foundation, 675 Mass Ave, 
 *	Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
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

#include "ggi-dl.h"

#define MANSYNC_CHILD
#define MANSYNC_ISASYNC (((struct Xhooks *)LIBGGI_PRIVATE(vis))->isasync)

#ifdef MANSYNC_CHILD
typedef struct {
	 ggi_visual **visuals;
	 int          nrvisuals;
	 int          nrsync;
} mansync_hook;

#define MANSYNC_CHILDPID (((struct Xhooks *)LIBGGI_PRIVATE(vis))->syncpid)
#define MANSYNC_OLDHANDLER (((struct Xhooks *)LIBGGI_PRIVATE(vis))->oldsynchandler)

/* This is defined in visual.c */
extern mansync_hook mansync_hook_with_a_clashpreventing_name;

#define MANSYNC_DOFLUSH { \
	if (mansync_hook_with_a_clashpreventing_name.nrsync) { \
		int i = 0; \
		while (i < mansync_hook_with_a_clashpreventing_name.nrvisuals) { \
			if (!XLIB_PRIV(mansync_hook_with_a_clashpreventing_name.visuals[i])->isasync) { \
				_GGIdoflush(XLIB_PRIV(mansync_hook_with_a_clashpreventing_name.visuals[i])); \
			} \
			i++; \
		} \
	} \
}
#elif defined(MANSYNC_PTHREAD)
#define MANSYNC_DOFLUSH _GGIdoflush(XLIB_PRIV(vis))
#else
#define MANSYNC_DOFLUSH #error NEED TO DEFINE MANSYNC_PTHREAD or MANSYNC_CHILD
#endif


struct Xhooks { 
	Display *display;
	int screen;
	Window window;
	XImage *ximage;
	GC gc;
	Colormap cmap;
	int cmap_first,cmap_last;
	int xoff,yoff;       /* We can pan, too */
	int ysplit;          /* Emulating Splitline ;-) */
	int XLibLock;        /* SpinLock would probably be more secure, but ... */
	ggi_color *colormap;
	int        nocols;   /* Number of colors in the colormap */
	int viswidth, visheight;
	int  isasync;
	int  relptr;
	unsigned int relptr_keymask;
	sint32 oldmousex;
	sint32 oldmousey;
	unsigned long red_mask;
	unsigned long green_mask;
	unsigned long blue_mask;
	short red_shift;
	short green_shift;
	short blue_shift;
#ifndef NO_SHM
	XShmSegmentInfo shminfo;               /* Segment info.  */
	int have_shm;
#endif
#ifdef MANSYNC_CHILD
	int  syncpid;
	void (*oldsynchandler) (int);
#endif
};

#define XLIB_PRIV(vis) ((struct Xhooks *)LIBGGI_PRIVATE(vis))

#define RELPTR_KEYS { XK_Control_L, XK_Alt_L, 'm' }
#define RELPTR_KEYINUSE (1 | (1<<1) | (1<<2))
#define RELPTR_NUMKEYS  3
