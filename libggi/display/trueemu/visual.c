/* $Id$
***************************************************************************

   Display-trueemu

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

#include "../common/parse-target.inc"
#include "../common/parse-options.inc"

#include "trueemu.h"


extern int _GGI_trueemu_resetmode(ggi_visual *vis);

static ggi_option trueemu_options[3] =
{
	{ "parent", "auto" },
	{ "dither", "auto" },
	{ "model",  "rgb"  }
};

int GGIdlinit(ggi_visual *vis, const char *args)
{
	TrueemuHook *th;

	char target[1024];


	DPRINT("display-trueemu: GGIdlinit start.\n");

	LIBGGI_FD(vis) = -1;

	if ((args == NULL) || (*args == 0)) {
		fprintf(stderr, "display-trueemu: needs the real target "
			"as argument.\n");
		return -1;
	}

	vis->gc = _ggi_malloc(sizeof(ggi_gc));

	th = LIBGGI_PRIVATE(vis) = _ggi_malloc(sizeof(TrueemuHook));

	th->parent_gt = GT_AUTO;
	th->flags = 0;
	th->mode  = 0;
	
	th->fb_ptr = NULL;


	/* handle arguments */

	if (getenv("GGI_TRUEEMU_OPTIONS") != 0) {
		if (_GGIparseoptions(getenv("GGI_TRUEEMU_OPTIONS"),
			trueemu_options, 3) == NULL) {
			
			fprintf(stderr, "display-trueemu: error in "
				"$GGI_TRUEEMU_OPTIONS.\n");
			free(th);
			return GGI_DL_ERROR;
		}
	}
	
	if (args) {
		if (_GGIparseoptions((char *)args, 
			trueemu_options, 3) == NULL) {
			
			fprintf(stderr, "display-trueemu: error in "
				"arguments.\n");
			free(th);
			return GGI_DL_ERROR;
		}
	}

	while (args && *args && isspace(*args)) args++;


	/* parse the results */

	DPRINT("trueemu: parent is '%s'.\n", trueemu_options[0].result);
	DPRINT("trueemu: dither is '%s'.\n", trueemu_options[1].result);
	DPRINT("trueemu: model  is '%s'.\n", trueemu_options[2].result);
	
	if (strcmp(trueemu_options[0].result, "auto") != 0) {
		ggi_mode parmode;
		ggiParseMode(trueemu_options[0].result, &parmode);
		th->parent_gt = parmode.graphtype;
	}

	if (strcmp(trueemu_options[1].result, "auto") != 0) {
		switch(trueemu_options[1].result[0]) {
			case '0': th->mode |= TRUEEMU_M_DITHER_0; break;
			case '2': th->mode |= TRUEEMU_M_DITHER_2; break;
			case '4': th->mode |= TRUEEMU_M_DITHER_4; break;
			default: fprintf(stderr, "display-trueemu: "
					"Unknown dither '%s'.\n",
					trueemu_options[1].result);
		}
	}

	if (trueemu_options[2].result[0] == 'r') {
		th->mode |= TRUEEMU_M_RGB;
	} else if (trueemu_options[2].result[0] == 'c') {
		th->mode |= TRUEEMU_M_CUBE;
	} else if (trueemu_options[2].result[0] == 'p') {
		th->mode |= TRUEEMU_M_PASTEL;
	} else {
		fprintf(stderr, "display-trueemu: Unknown model '%s'.\n",
					trueemu_options[2].result);
	}


	/* open the parent visual */

	DPRINT("display-trueemu: opening target: %s\n", args);

	if (_GGIparsetarget((char *) args, target, 1024) == NULL) {
		/* error occurred */
		free(th);
		return GGI_DL_ERROR;
	}

	if (*target == 0) {
		fprintf(stderr, "display-trueemu: missing target.\n");
		free(th);
		return GGI_DL_ERROR;
	}

	th->parent = ggiOpen(target, NULL);

	if (th->parent == NULL) {
		fprintf(stderr, "display-trueemu: Failed to open "
			"target: %s\n", target);
		free(th);
		return GGI_DL_ERROR;
	}
	
	ggiSetFlags(th->parent, GGIFLAG_ASYNC);


	/* Mode management */
	vis->opdisplay->getmode = GGI_trueemu_getmode;
	vis->opdisplay->setmode = GGI_trueemu_setmode;
	vis->opdisplay->checkmode = GGI_trueemu_checkmode;
	vis->opdisplay->getapi = GGI_trueemu_getapi;
	vis->opdisplay->flush = GGI_trueemu_flush;
	vis->opdisplay->setflags = GGI_trueemu_setflags;
	
	/* Event management */
	vis->opdisplay->eventpoll = GGI_trueemu_eventpoll;
	vis->opdisplay->eventread = GGI_trueemu_eventread;
	vis->opdisplay->seteventmask = GGI_trueemu_seteventmask;

	DPRINT("display-trueemu: GGIdlinit succeeded.\n");

	return GGI_DL_OPDISPLAY;
}


int GGIdlcleanup(ggi_visual *vis)
{
	DPRINT("display-trueemu: GGIdlcleanup start.\n");

	_GGI_trueemu_resetmode(vis);

	DPRINT("display-trueemu: GGIdlcleanup done.\n");

	return 0;
}

#include <ggi/internal/ggidlinit.h>
