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

#ifndef _DISPLAY_DEVFB_H
#define _DISPLAY_DEVFB_H

#include <unistd.h>

#include "ggi-dl.h"

#include <linux/fb.h>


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


typedef struct fbdev_hook
{
	int flags;

	int fb_fd;
	int kbd_fd;
	int mouse_fd;
	int joystick_fd;

	void *fb_ptr;
	long  fb_size;
	long  mmap_size;

	char *devicetype;
	char *mousetype;
	char *joysticktype;
	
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


/* internal routines */

extern int  vtswitch_open(ggi_visual *vis);
extern void vtswitch_close(ggi_visual *vis);

extern int  fbdev_framebuf_open(ggi_visual *vis);
extern void fbdev_framebuf_close(ggi_visual *vis);

extern void fbdev_init_keyboard(ggi_visual *vis, int fd);
extern void fbdev_exit_keyboard(ggi_visual *vis);

extern int  fbdev_init_mouse(ggi_visual *vis, char *typename);
extern void fbdev_exit_mouse(ggi_visual *vis);

extern void fbdev_handle_kbd_data(ggi_visual *vis);
extern void fbdev_handle_mouse_data(ggi_visual *vis);
extern void fbdev_handle_switch_data(ggi_visual *vis);

extern void fbdev_save_palette(ggi_visual *vis);
extern void fbdev_restore_palette(ggi_visual *vis);


#endif  /* _DISPLAY_DEVFB_H */
