/* ------------------------------------------------------------------------ 
 *	pan.c  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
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

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>

#include <sys/ioctl.h>
#include <sys/mman.h>

#include <linux/fb.h>

#include <ggi/libggi.h>

#include "ggi-dl.h"
#include "internal.h"
#include "debug.h"

#include "fbdev.h"


int GGIsetorigin(ggi_visual *vis, int x, int y)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	int max_x = LIBGGI_MODE(vis)->virt.x - LIBGGI_MODE(vis)->visible.x;
	int max_y = LIBGGI_MODE(vis)->virt.y - LIBGGI_MODE(vis)->visible.y;

	struct fb_var_screeninfo var;

	int err;


	if ((x < 0) || (y < 0) || (x > max_x) || (y > max_y)) {
		DPRINT("display-fbdev: panning out of range:"
			"(%d,%d) > (%d,%d)\n", x, y, max_x, max_y);
		return -1;
	}

	err = ioctl(ff->fb_fd, FBIOGET_VSCREENINFO, &var); if (err) {
		DPRINT("display-fbdev: GET_VSCREENINFO failed.\n");
		return err;
	}

	var.xoffset = x;
	var.yoffset = y;

	err = ioctl(ff->fb_fd, FBIOPAN_DISPLAY, &var); if (err) {
		DPRINT("display-fbdev: PAN_DISPLAY failed.\n");
		return err;
	}

	return 0;
}


int GGIsetsplitline(ggi_visual *vis, int y)
{
	/* NOTE: not implemented at the moment */

	return -1;
}
