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

#include <unistd.h>
#include <sys/fcntl.h>
#include <stdlib.h>
#include <signal.h>

#include "glidevisual.h"
#include "ggi-dl.h"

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

int GGIdlinit(ggi_visual *vis, const char *args)
{
	struct glide_hooks *glideinfo;
	
	DPRINT("GLIDE-lib starting\n");

	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));
	LIBGGI_PRIVATE(vis) = glideinfo = _ggi_malloc(sizeof(struct glide_hooks));
	glideinfo->opmansync=_ggi_malloc(sizeof(_ggi_opmansync));
	
	glideinfo->flushlock = 0;
	glideinfo->mouse_fd = -1;
	
	if (!_ggiAddDL(vis, "helper-mansync", (char *)glideinfo->opmansync, 0))
	{
		fprintf(stderr, "display-glide: Could not load required helper-mansync!\n");
		return GGI_DL_ERROR;
	}
	
	MANSYNC_init(vis);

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
	vis->opdisplay->setflags = GGIsetflags;

	/* Has Event management */
	vis->opdisplay->eventpoll = GGIeventpoll;
	vis->opdisplay->eventread = GGIeventread;
	vis->opdisplay->seteventmask = GGIseteventmask;
	
	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct glide_hooks *glideinfo = LIBGGI_PRIVATE(vis);

	MANSYNC_deinit(vis);

	LIBGGI_ASSERT(glideinfo != NULL,
		      "glide: Visual NULL in GGIdlcleanup!");

	_GGIfreedbs(vis);
	free(glideinfo->opmansync);
	free(glideinfo);

	free(LIBGGI_GC(vis));
	
	grGlideShutdown();

#ifdef ALWAYS_SEGFAULT_ON_EXIT
	if(!_ggiDebugState)
		signal(SIGSEGV,_exit);
#endif
	return 0;
}

#include "ggidlinit.h"
