/* ------------------------------------------------------------------------ 
 *	mode.c  :  Display-FBDEV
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
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <signal.h>
#include <errno.h>

#include "ggi-dl.h"

#include "fbdev.h"

#define NO_GGIparsetarget
#include "../common/parsing.inc"

extern void _GGIresetmode(ggi_visual *vis);

int GGIdlinit(ggi_visual *vis, const char *args)
{
	ggi_option fbdev_options[2] = {
		{ "-mouse",    "none" },
		{ "-joystick", "none" },
	};
	int fd;
	fbdev_hook *ff;

	DPRINT("display-fbdev: GGIdlinit start.\n");


	LIBGGI_PRIVATE(vis) = ff = _ggi_malloc(sizeof(fbdev_hook));

	ff->fb_fd    = -1;
	ff->kbd_fd   = -1;
	ff->mouse_fd = -1;

	ff->fb_ptr = NULL;

	LIBGGI_FD(vis) = LIBGGI_SELECT_FD(vis) = -1;

	
	/* handle args */

	if (getenv("GGI_FBDEV_OPTIONS") != 0) {
		if (_GGIparseoptions(getenv("GGI_FBDEV_OPTIONS"),
			fbdev_options, 2) == NULL) {
			
			fprintf(stderr, "display-fbdev: error in "
				"$GGI_FBDEV_OPTIONS.\n");
			free(ff);
			return GGI_DL_ERROR;
		}
	}
	
	if (args) {
		if (_GGIparseoptions((char *)args, fbdev_options, 2)==NULL) {
			
			fprintf(stderr, "display-fbdev: error in "
				"arguments.\n");
			free(ff);
			return GGI_DL_ERROR;
		}
	}

	while (args && *args && isspace(*args)) args++;

	if (args && *args) {
		ff->devicetype = strdup(args);
	} else if (getenv("FRAMEBUFFER") != NULL) {
		ff->devicetype = strdup(getenv("FRAMEBUFFER"));
	} else {
		ff->devicetype = strdup("/dev/fb0");
	}
	
	if ((fd = open(ff->devicetype, O_RDONLY)) < 0) {
		fprintf(stderr, "display-fbdev: unable to open framebuffer "
			"device: %s\n", ff->devicetype);
		free(ff->devicetype);
		free(ff);
		return GGI_DL_ERROR;
	}
	close(fd);

	ff->mousetype    = strdup(fbdev_options[0].result);
	ff->joysticktype = strdup(fbdev_options[1].result);

	fprintf(stderr, "display-fbdev: devfile='%s' mouse='%s' "
		"joystick='%s'.\n", ff->devicetype, 
		ff->mousetype, ff->joysticktype);


	/* Has mode management */

	vis->gc = _ggi_malloc(sizeof(ggi_gc));

	vis->opdisplay->getmode   = GGIgetmode;
	vis->opdisplay->setmode   = GGIsetmode;
	vis->opdisplay->checkmode = GGIcheckmode;
	vis->opdisplay->getapi    = GGIgetapi;
	vis->opdisplay->flush     = GGIflush;
	vis->opdisplay->setflags  = GGIsetflags;
		
	/* Has Event management */
	vis->opdisplay->eventpoll = GGIeventpoll;
	vis->opdisplay->eventread = GGIeventread;
	vis->opdisplay->seteventmask = GGIseteventmask;

	vis->opdraw->setorigin = GGIsetorigin;

	DPRINT("display-fbdev: GGIdlinit success.\n");

	return GGI_DL_OPDISPLAY | GGI_DL_OPDRAW;
}


int GGIdlcleanup(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	DPRINT("display-fbdev: GGIdlcleanup start.\n");

	_GGIresetmode(vis);

#if 0  /* NOTE: moved to _GGIresetmode() */

	if (ff->fb_ptr != NULL) {
		munmap(ff->fb_ptr, ff->mmap_size);
		ff->fb_ptr = NULL;
	}

	if (ff->fb_fd >= 0) {
		fbdev_restore_palette(vis);
		fbdev_framebuf_close(vis);
	}

	if (ff->kbd_fd >= 0) {
		fbdev_exit_keyboard(vis);
		fbdev_exit_mouse(vis);

		vtswitch_close(vis);

		ff->kbd_fd = -1;
	}
#endif

	if (ff->devicetype)   free(ff->devicetype);
	if (ff->mousetype)    free(ff->mousetype);
	if (ff->joysticktype) free(ff->joysticktype);

	free(ff);

	LIBGGI_PRIVATE(vis) = NULL;

	DPRINT("display-fbdev: GGIdlcleanup done.\n");

	return 0;
}


int GGIflush(ggi_visual *vis)
{
	/* !!! Call GGIpollevent here.  This is so that stupid
	 * applications (or maybe very slow ones :) that don't call
	 * GGIpollevent very often (but *do* call ggiFlush) don't
	 * prevent console switching.
	 */
	 
	return 0;
}


#include "ggidlinit.h"
