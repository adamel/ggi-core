/* $Id$
******************************************************************************

   Display-Xlib: data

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

ggifunc_flush		GGI_X_flush;
ggifunc_getmode		GGI_X_getmode;
ggifunc_setmode		GGI_X_setmode;
ggifunc_checkmode	GGI_X_checkmode;
ggifunc_getapi 		GGI_X_getapi;
ggifunc_setflags	GGI_Xlib_setflags;

ggifunc_eventpoll	GGI_X_eventpoll;
ggifunc_eventread	GGI_X_eventread;
ggifunc_seteventmask	GGIseteventmask;

ggifunc_setpalvec	GGI_X_setpalvec;

ggifunc_drawpixel	GGI_Xlib_drawpixel;
ggifunc_putpixel	GGI_Xlib_putpixel;
ggifunc_getpixel	GGI_Xlib_getpixel;

ggifunc_drawline	GGI_Xlib_drawline;
ggifunc_drawhline	GGI_Xlib_drawhline;
ggifunc_puthline	GGI_Xlib_puthline;
ggifunc_drawvline	GGI_Xlib_drawvline;
ggifunc_putvline	GGI_Xlib_putvline;
	 
ggifunc_drawbox		GGI_Xlib_drawbox;
ggifunc_putbox		GGI_Xlib_putbox;
ggifunc_copybox		GGI_Xlib_copybox;
ggifunc_getbox		GGI_Xlib_getbox;
ggifunc_fillscreen	GGI_Xlib_fillscreen;

struct Xhooks { 
	Display *display;
	Colormap cmap;
	int cmap_first,cmap_last;
	Window window;
	GC  gc;
	GC  tempgc;          /* Used in putpixel */
	void *XLibLock;
	int screen;
	int        nocols;   /* Number of colors in the colormap */
	int viswidth, visheight;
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

	/* default kbd rates: */
	int  initial_key_delay;
	int  key_delay;

	struct timeval last_tv;
	int  last_time;
	int  last_repeating;
	
	uint32 last_sym;
	uint32 last_label;
	uint32 last_button;

	/* Optional: To get kbd repeat rate settings: */
#ifdef XF86MISC
	XF86MiscKbdSettings kbdinfo;
#endif

};

#define XLIB_PRIV(vis) ((struct Xhooks *)LIBGGI_PRIVATE(vis))

#define RELPTR_KEYS { XK_Control_L, XK_Alt_L, 'm' }
#define RELPTR_KEYINUSE (1 | (1<<1) | (1<<2))
#define RELPTR_NUMKEYS  3

#define XLIB_DOSYNC(vis) \
{\
	if (!(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))\
		GGI_X_flush(vis, 1);\
}
