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
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <signal.h>
#include <errno.h>

#include "ggi-dl.h"

#include "fbdev.h"


static char *fbdev_copy_arg(char **argvar)
{
	char *s, *t, *result;

	for (s = (*argvar); *s && (*s != ':'); s++) {
	}

	result = t = _ggi_malloc(s - (*argvar) + 1);

	for (s = (*argvar); *s && (*s != ':'); s++) {
		*t++ = *s;
	}

	*t = 0;
	*argvar = (*s == ':') ? s+1 : s;

	return result;
}


/* 
 * We are guaranteed to have been checked already...
 */

int GGIdlinit(ggi_visual *vis, const char *args)
{
	fbdev_hook *ff;

	DPRINT("display-fbdev: GGIdlinit start.\n");


	LIBGGI_PRIVATE(vis) = ff = _ggi_malloc(sizeof(fbdev_hook));

	ff->fb_fd    = -1;
	ff->kbd_fd   = -1;
	ff->mouse_fd = -1;

	ff->fb_ptr = NULL;

	LIBGGI_FD(vis) = LIBGGI_SELECT_FD(vis) = -1;

	
	/* handle args */

	if (args && *args && (*args != ':')) {
		ff->devfilename = fbdev_copy_arg((char **) &args);
	} else if (getenv("FRAMEBUFFER") != NULL) {
		ff->devfilename = strdup(getenv("FRAMEBUFFER"));
	} else {
		ff->devfilename = strdup("/dev/fb0");
	}
	
	if (args && *args && (*args != ':')) {
		ff->mousetypename = fbdev_copy_arg((char **) &args);
	} else if (getenv("LIBGGI_MOUSE") != NULL) {
		ff->mousetypename = strdup(getenv("LIBGGI_MOUSE"));
	} else {
		ff->mousetypename = NULL;   /* try autodetecting */
	}
	
	fprintf(stderr, "display-fbdev: devfile='%s' mousetype='%s'.\n",
		ff->devfilename, ff->mousetypename);


	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 10) {
		
		/* Has mode management */
		
		vis->opdisplay->getmode   = GGIgetmode;
		vis->opdisplay->setmode   = GGIsetmode;
		vis->opdisplay->checkmode = GGIcheckmode;
		vis->opdisplay->flush     = GGIflush;
		vis->opdisplay->setflags  = GGIsetflags;
	}

	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 15) {
		
		/* Has Event management */
		
		vis->opdisplay->eventpoll = GGIeventpoll;
		vis->opdisplay->eventread = GGIeventread;
	}

	vis->opdraw->setorigin = GGIsetorigin;

	DPRINT("display-fbdev: GGIdlinit success.\n");

	return GGI_DL_OPDISPLAY | GGI_DL_OPDRAW;
}


int GGIdlcleanup(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	DPRINT("display-fbdev: GGIdlcleanup start.\n");

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
		munmap(LIBGGI_FB_LINEAR(vis), LIBGGI_FB_LINEAR_SIZE(vis));

		LIBGGI_FB_LINEAR(vis) = ff->fb_ptr = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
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

	if (ff->devfilename)   free(ff->devfilename);
	if (ff->mousetypename) free(ff->mousetypename);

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
