/* ------------------------------------------------------------------------
 *	fbdev.h  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 * 	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * ------------------------------------------------------------------------
 */

#ifndef _DISPLAY_FBDEV_H
#define _DISPLAY_FBDEV_H

#include <unistd.h>
#include <termios.h>
#include <linux/fb.h>

#include "ggi-dl.h"


/**************************************************
 **
 **  FbDev private defines
 **
 **************************************************/

#ifndef NULL
#define NULL  ((void *) 0L)
#endif

#ifndef MIN
#define MIN(a, b)  ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b)  ((a) > (b) ? (a) : (b))
#endif

#ifndef ABS
#define ABS(n)  (((n) < 0) ? -(n) : (n))
#endif


/* Visual-specific private data */

typedef struct fbdev_hook
{
	int flags;

	void *kbd_priv;
	
	int mouse_fd;
	void *mouse_priv;
	char *mousetype;

	int joy_fd;
	void *joy_priv;
	char *joysticktype;

	int orb_fd;
	void *orb_priv;
	char *orbtype;

	int fb_fd;
	void *fb_ptr;
	long  fb_size;
	char *devicetype;

	long  mmap_size;
	struct fb_var_screeninfo var;

	struct fb_var_screeninfo orig_var;
	struct fb_fix_screeninfo orig_fix;

	uint16 reds[256];
	uint16 greens[256];
	uint16 blues[256];
	
	uint16 orig_reds[256];
	uint16 orig_greens[256];
	uint16 orig_blues[256];
	
} fbdev_hook;

#define FBDEV_PRIV(vis) ((fbdev_hook *)LIBGGI_PRIVATE(vis))


/* L_common routines */

extern int  vtswitch_open(ggi_visual *vis);
extern void vtswitch_close(ggi_visual *vis);

extern int  keyboard_init(ggi_visual *vis);
extern void keyboard_exit(ggi_visual *vis);
extern void keyboard_handle_data(ggi_visual *vis);

extern int  mouse_init(ggi_visual *vis, char *typename);
extern void mouse_exit(ggi_visual *vis);
extern void mouse_handle_data(ggi_visual *vis);

/* internal routines */

extern int  fbdev_framebuf_open(ggi_visual *vis);
extern void fbdev_framebuf_close(ggi_visual *vis);
extern void fbdev_handle_switch_data(ggi_visual *vis);
extern void fbdev_save_palette(ggi_visual *vis);
extern void fbdev_restore_palette(ggi_visual *vis);


#endif  /* _DISPLAY_FBDEV_H */
