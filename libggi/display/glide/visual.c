/* 
   LibGGI GLIDE target

   Copyright (C) 1997-1998 Jon Taylor	[taylorj@ecs.csus.edu]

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
*/

#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

#include <sys/ioctl.h>

#include <linux/vt.h>
#include <linux/kd.h>

#include <ggi/internal/ggi-dl.h>
#include "glidevisual.h"

#include "../common/parse-options.inc"

#if 0 /* Don't use DirectBuffer */
void _GGIfreedbs(ggi_visual *vis)
{
	int i;
	int first = LIBGGI_APPLIST(vis)->first_targetbuf;
	int last = LIBGGI_APPLIST(vis)->last_targetbuf;
	
	if (first < 0) {
		return;
	}
	for (i = (last - first); i >= 0; i--) {
		_ggi_db_free(LIBGGI_APPBUFS(vis)[i]);
		_ggi_db_del_buffer(LIBGGI_APPLIST(vis), i);
	}
}
#endif

static ggi_option glide_options[1] = 
{
	{ "mouse",  "" }
};

int GGIdlinit(ggi_visual *vis, const char *args)
{
	struct glide_hooks *glidehook;
	
	DPRINT("GLIDE-lib starting\n");

	LIBGGI_PRIVATE(vis) = glidehook
		= _ggi_malloc(sizeof(struct glide_hooks));

	glidehook->setmodesuccess = 0;

	MOUSE_FD(vis) = LIBGGI_FD(vis) = LIBGGI_SELECT_FD(vis) = -1;

	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	/* handle args */

	if (getenv("GGI_GLIDE_OPTIONS") != 0) {
		if (_GGIparseoptions(getenv("GGI_GLIDE_OPTIONS"),
			glide_options, 1) == NULL) {
			fprintf(stderr, "display-glide: error in "
				"$GGI_GLIDE_OPTIONS.\n");
			free(glidehook);
			return GGI_DL_ERROR;
		}
	}
	
	if (args) {
		if (_GGIparseoptions((char *)args, glide_options, 1)==NULL) {
			
			fprintf(stderr, "display-glide: error in "
				"arguments.\n");
			free(glidehook);
			return GGI_DL_ERROR;
		}
	}
	
	if (*glide_options[0].result) {
		glidehook->mousetype = glide_options[0].result;
	} else {
		glidehook->mousetype = glide_options[1].result;
	}

	fprintf(stderr, "display-glide: mouse='%s'\n", glidehook->mousetype);

	/* Prevent 3DFX splash-screen from being displayed */
	if (getenv("FX_GLIDE_NO_SPLASH") == NULL)
		setenv("FX_GLIDE_NO_SPLASH", "1", 0);

	grGlideInit();
	grSstSelect(0);
	
	/* Has mode management */
	vis->opdisplay->flush = GGIflush;
	vis->opdisplay->getmode = GGIgetmode;
	vis->opdisplay->setmode = GGIsetmode;
	vis->opdisplay->checkmode = GGIcheckmode;
	vis->opdisplay->getapi = GGIgetapi;
	vis->opdisplay->flush = GGIflush;	

	/* Has Event management */
	vis->opdisplay->eventpoll = GGIeventpoll;
	vis->opdisplay->eventread = GGIeventread;
	vis->opdisplay->seteventmask = GGIseteventmask;

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);

	LIBGGI_ASSERT(glidehook != NULL,
		      "glide: Visual NULL in GGIdlcleanup!");

#if 0 /* Don't use DirectBuffer */
	_GGIfreedbs(vis);
#endif
	if (glidehook->setmodesuccess) {
		mouse_exit(vis);
		keyboard_exit(vis);
		vtswitch_close(vis);
	}

	free(glidehook);

	free(LIBGGI_GC(vis));
	
	grGlideShutdown();

	return 0;
}

#include <ggi/internal/ggidlinit.h>
