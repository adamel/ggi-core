/* --------------------------------------------------------------------------- 
** LibGGI GLIDE target
** ---------------------------------------------------------------------------
** Copyright (C) 1997, Jon Taylor <taylorj@ecs.csus.edu>
**
** This library is free software; you can redistribute it and/or
** modify it under the terms of the GNU Library General Public
** License as published by the Free Software Foundation; either
** version 2 of the License, or (at your option) any later version.
**
** You should have received a copy of the GNU Library General Public
** License along with this library; if not, write to the Free
** Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
** ---------------------------------------------------------------------------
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
	
	for (i = LIBGGI_APPLIST(vis)->num - 1; i >= 0; i--)
	{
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

	if (!_ggiAddDL(vis, "helper-mansync", (char *)glideinfo->opmansync, 0))
	{
		fprintf(stderr, "display-glide: Could not load required helper-mansync!\n");
		return GGI_DL_ERROR;
	}
	
	MANSYNC_init(vis);

	grGlideInit();
	grSstSelect(0);
	
	/* Has mode management */
	vis->opdisplay->flush = GGIflush;
	vis->opdisplay->getmode = GGIgetmode;
	vis->opdisplay->setmode = GGIsetmode;
	vis->opdisplay->checkmode = GGIcheckmode;
	vis->opdisplay->setflags = GGIsetflags;

	/* Has Event management */
	vis->opdisplay->eventpoll = GGIeventpoll;
	vis->opdisplay->eventread = GGIeventread;
	vis->opdisplay->seteventmask = GGIseteventmask;
	
	return GGI_DL_OPDISPLAY | GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct glide_hooks *glideinfo = LIBGGI_PRIVATE(vis);
	
	MANSYNC_deinit(vis);
	
	_GGIfreedbs(vis);
	
	grGlideShutdown();
	
	return 0;
}

#include "ggidlinit.h"
