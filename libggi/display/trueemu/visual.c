/* ------------------------------------------------------------------------
 *	visual.c  - part of the TrueEmu target of GGI.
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

#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <signal.h>
#include <sys/wait.h>

#include "ggi-dl.h"
#include "../common/parsing.inc"

#include "trueemu.h"


#define TERMINATOR(c)  (((c) == 0) || isspace(c) || ((c) == ':'))
	
#define SKIP_ARG  \
	do { while (isspace(*args)) args++; if (*args == ':') args++;  \
	} while (0)
	
static char *parse_arguments(TrueemuHook *th, char *args)
{
	for (;;) {
		while (isspace(*args)) args++;

		if (args[0] != '-') {
			break;
		}
		
		if ((strncmp(args, "-r", 2) == 0) && TERMINATOR(args[2])) {
		    
			th->mode |= TRUEEMU_M_RGB;
			args += 2; SKIP_ARG;
			continue;
		}
	
		if ((strncmp(args, "-c", 2) == 0) && TERMINATOR(args[2])) {
		    
			th->mode |= TRUEEMU_M_CUBE;
			args += 2; SKIP_ARG;
			continue;
		}
	
		if ((strncmp(args, "-p", 2) == 0) && TERMINATOR(args[2])) {

			th->mode |= TRUEEMU_M_PASTEL;
			args += 2; SKIP_ARG;
			continue;
		}
	
		if ((strncmp(args, "-d", 2) == 0) && isdigit(args[2]) &&
		    TERMINATOR(args[3])) {
		
			switch (args[2]) {

				case '0':
					th->mode |= TRUEEMU_M_DITHER_0;
					break;

				case '2':
					th->mode |= TRUEEMU_M_DITHER_2;
					break;

				case '4':
					th->mode |= TRUEEMU_M_DITHER_4;
					break;

				default:
					fprintf(stderr, "display-trueemu: "
						"Unknown dither '%c'.\n", 
						args[3]);
					return NULL;
			}

			args += 3; SKIP_ARG;
			continue;
		}
			
		if ((strncmp(args, "-f", 2) == 0) && isdigit(args[2])) {
		
			int depth;
			
			args += 2;
			depth = (*args++) - '0';

			if (isdigit(*args)) {
				depth = (depth*10) + (*args++ - '0');
			}

			switch (depth) {

				case 4:  th->parent_gt = GT_4BIT;  break;
				case 8:  th->parent_gt = GT_8BIT;  break;
				case 15: th->parent_gt = GT_15BIT; break;
				case 16: th->parent_gt = GT_16BIT; break;
				case 24: th->parent_gt = GT_24BIT; break;
				case 32: th->parent_gt = GT_32BIT; break;

				default:
					fprintf(stderr, "display-trueemu: "
					"Bad depth %d.\n", depth);
				return NULL;
			}

			SKIP_ARG;
			continue;
		}
			
		fprintf(stderr, "display-trueemu: Unknown argument -%c "
			"or syntax error.\n", args[1]);
	}

	return args;
}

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

	th = LIBGGI_PRIVATE(vis) = _ggi_malloc(sizeof(TrueemuHook));

	th->parent_gt = GT_AUTO;  /* !!! */
	th->flags = 0;
	th->mode  = 0;
	

	/* handle arguments */

	args = parse_arguments(th, (char *) args);

	if (args == NULL) {
		free(th);
		return GGI_DL_ERROR;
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


	/* override stuff */
	
	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 10) {

		/* Has mode management */

		vis->opdisplay->getmode = GGIgetmode;
		vis->opdisplay->setmode = GGIsetmode;
		vis->opdisplay->checkmode = GGIcheckmode;
                vis->opdisplay->flush = GGIflush;
		vis->opdisplay->setflags = GGIsetflags;
	}
	
	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 15) {

		/* Has event management */

		vis->opdisplay->eventpoll = GGIeventpoll;
		vis->opdisplay->eventread = GGIeventread;
	}

	DPRINT("display-trueemu: GGIdlinit succeeded.\n");

	return GGI_DL_OPDISPLAY;
}


int GGIdlcleanup(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);

	DPRINT("display-trueemu: GGIdlcleanup start.\n");

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
		
		trueemuClose(vis);

		free(LIBGGI_FB_LINEAR(vis));
		LIBGGI_FB_LINEAR(vis) = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
	}

	if (th->parent != NULL) {
		ggiClose(th->parent);
		th->parent = NULL;
	}

	free(th);
	LIBGGI_PRIVATE(vis) = NULL;

	DPRINT("display-trueemu: GGIdlcleanup done.\n");

	return 0;
}

#include "ggidlinit.h"
