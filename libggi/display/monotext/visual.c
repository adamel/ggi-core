/* ------------------------------------------------------------------------
 *	visual.c  - part of the MonoText target of GGI.
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	This library is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this library; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
 */

#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <ctype.h>
#include <sys/wait.h>

#include "ggi-dl.h"

#include "monotext.h"

#include "../common/parsing.inc"


#define TERMINATOR(c)  (((c) == 0) || isspace(c) || ((c) == ':'))
	
#define SKIP_ARG  \
	do { while (isspace(*args)) args++; if (*args == ':') args++;  \
	} while (0)
	
static char *parse_arguments(MonotextHook *mt, char *args)
{
	for (;;) {
		while (isspace(*args)) args++;

		if (args[0] != '-') {
			break;
		}
		
		if ((strncmp(args, "-a", 2) == 0) && isdigit(args[2]) &&
		    TERMINATOR(args[3])) {
		    
			switch (args[2]) {

				case '1': mt->accuracy.x = 1;
				          mt->accuracy.y = 1; break;
			
				case '2': mt->accuracy.x = 1;
				          mt->accuracy.y = 2; break;
			
				case '3': mt->accuracy.x = 2;
				          mt->accuracy.y = 2; break;
			
				case '4': mt->accuracy.x = 2;
				          mt->accuracy.y = 4; break;
			
				case '5': mt->accuracy.x = 4;
				          mt->accuracy.y = 4; break;

				default:
					fprintf(stderr, "display-monotext: "
						"Unknown accuracy '%c'.\n",
						args[2]);
					return NULL;
			}

			args += 3; SKIP_ARG;
			continue;
		}
	
		fprintf(stderr, "display-trueemu: Unknown argument -%c "
			"or syntax error.\n", args[1]);
	}

	return args;
}


int GGIdlinit(ggi_visual *vis, const char *args)
{
	MonotextHook *mt;

	char buf[256];
	char target[1024];


	DPRINT("display-monotext: GGIdlinit start.\n");

	LIBGGI_FD(vis) = -1;

	if ((args == NULL) || (*args == 0)) {
		fprintf(stderr, "display-monotext: needs the real target "
			"as argument.\n");
		return -1;
	}

	mt = LIBGGI_PRIVATE(vis) = _ggi_malloc(sizeof(MonotextHook));


	/* set defaults */

	mt->parent_gt = GT_TEXT16;
	mt->flags = 0;
	mt->accuracy.x = 2; mt->accuracy.y = 4;
	mt->squish.x = mt->squish.y = 1;
	

	/* handle arguments */

	args = parse_arguments(mt, (char *) args);

	if (args == NULL) {
		free(mt);
		return GGI_DL_ERROR;
	}


	/* open the parent visual */

	DPRINT("display-monotext: opening target: %s\n", args);

	if (_GGIparsetarget((char *) args, target, 1024) == NULL) {
		/* error occurred */
		free(mt);
		return GGI_DL_ERROR;
	}

	if (*target == 0) {
		fprintf(stderr, "display-monotext: missing target.\n");
		free(mt);
		return GGI_DL_ERROR;
	}

	mt->parent = ggiOpen(target, NULL);

	if (mt->parent == NULL) {
		fprintf(stderr, "display-monotext: Failed to open "
			"target: %s\n", target);
		free(mt);
		return GGI_DL_ERROR;
	}
	
	ggiSetFlags(mt->parent, GGIFLAG_ASYNC);


	/* override stuff */
	
	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 10) {

		/* Has mode management */

		vis->opdisplay->getmode = GGIgetmode;
		vis->opdisplay->setmode = GGIsetmode;
		vis->opdisplay->checkmode = GGIcheckmode;
                vis->opdisplay->flush = GGIflush;
	}
	
	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 15) {

		/* Has event management */

		vis->opdisplay->eventpoll = GGIeventpoll;
		vis->opdisplay->eventread = GGIeventread;
	}

	DPRINT("display-monotext: GGIdlinit succeeded.\n");

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);

	DPRINT("display-monotext: GGIdlcleanup start.\n");

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
		
		monotextClose(vis);

		free(LIBGGI_FB_LINEAR(vis));
		LIBGGI_FB_LINEAR(vis) = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
	}

	if (mt->parent != NULL) {
		ggiClose(mt->parent);
		mt->parent = NULL;
	}

	free(mt);
	LIBGGI_PRIVATE(vis) = NULL;

	DPRINT("display-monotext: GGIdlcleanup done.\n");

	return 0;
}

#include "ggidlinit.h"
