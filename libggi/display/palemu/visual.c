/* $Id$
***************************************************************************

   Display-palemu: initialization

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

***************************************************************************
*/

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <ggi/internal/ggi-dl.h>

#include "palemu.h"

#include "../common/parse-target.inc"
/* faciturum: #include "../common/parse-options.inc" */

int GGIdlinit(ggi_visual *vis, const char *args)
{
	PalemuHook *ph;

	char target[1024];


	DPRINT("display-palemu: GGIdlinit start.\n");

	LIBGGI_FD(vis) = -1;

	if ((args == NULL) || (*args == 0)) {
		fprintf(stderr, "display-palemu: needs the real target "
			"as argument.\n");
		return -1;
	}

	ph = LIBGGI_PRIVATE(vis) = _ggi_malloc(sizeof(PalemuHook));

	vis->gc = _ggi_malloc(sizeof(ggi_gc));


	/* set defaults */

	ph->parent_gt = GT_32BIT;  /* !!! */
	ph->flags = 0;
	

#if 0  /* !!! implement "-f" option */

	/* handle arguments */

	args = parse_arguments(ph, (char *) args);

	if (args == NULL) {
		free(ph);
		return GGI_DL_ERROR;
	}
#endif 

	/* open the parent visual */

	DPRINT("display-palemu: opening target: %s\n", args);

	if (_GGIparsetarget((char *) args, target, 1024) == NULL) {
		/* error occurred */
		free(ph);
		return GGI_DL_ERROR;
	}

	if (*target == 0) {
		fprintf(stderr, "display-palemu: missing target.\n");
		free(ph);
		return GGI_DL_ERROR;
	}

	ph->parent = ggiOpen(target, NULL);

	if (ph->parent == NULL) {
		fprintf(stderr, "display-palemu: Failed to open "
			"target: %s\n", target);
		free(ph);
		return GGI_DL_ERROR;
	}
	
	ggiSetFlags(ph->parent, GGIFLAG_ASYNC);


	/* Has mode management */
	
	vis->opdisplay->getmode = GGI_palemu_getmode;
	vis->opdisplay->setmode = GGI_palemu_setmode;
	vis->opdisplay->checkmode = GGI_palemu_checkmode;
	vis->opdisplay->getapi = GGI_palemu_getapi;
	vis->opdisplay->flush = GGI_palemu_flush;
	vis->opdisplay->setflags = GGI_palemu_setflags;
	
	vis->opdisplay->eventpoll = GGI_palemu_eventpoll;
	vis->opdisplay->eventread = GGI_palemu_eventread;
	vis->opdisplay->seteventmask = GGI_palemu_seteventmask;
	
	DPRINT("display-palemu: GGIdlinit succeeded.\n");

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	DPRINT("display-palemu: GGIdlcleanup start.\n");

	if (ph->fb_ptr != NULL) {
		palemuClose(vis);
		free(ph->fb_ptr);
		ph->fb_ptr = NULL;
	}

	if (ph->parent != NULL) {
		ggiClose(ph->parent);
		ph->parent = NULL;
	}

	free(ph);
	LIBGGI_PRIVATE(vis) = NULL;

	DPRINT("display-palemu: GGIdlcleanup done.\n");

	return 0;
}

#include <ggi/internal/ggidlinit.h>
