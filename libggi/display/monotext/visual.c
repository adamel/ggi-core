/* ------------------------------------------------------------------------
 *	visual.c  - part of the MonoText target of GGI.
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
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
#include <fcntl.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/wait.h>

#include "debug.h"
#include "ggi-dl.h"

#include "monotext.h"

#include "../common/parsing.inc"


static void syncer_process(ggi_visual *vis)
{
	/* The child sends a SYNCSIGNAL signal to tell the
	 * parent to do a flush.
	 */
	 
	pid_t ppid = getppid();

	DPRINT("display-monotext: Sync process started.\n");

	signal(SYNCSIGNAL, SIG_IGN);

	for (;;) {
		struct timeval tv;

		tv.tv_sec  = 0;
		tv.tv_usec = 1000000 / SYNCFPS;

		while (select(0, NULL, NULL, NULL, &tv) == EINTR) {
		}

		if (kill(ppid, SYNCSIGNAL) != EOK) {
			_exit(0);
		}
	}
}

static int parse_mode(MonotextHook *mt, char *mode)
{
	if (*mode == 0) {
		return EOK;
	}

	if (isdigit(mode[0]) && (mode[1] == 'x') && isdigit(mode[2])) {

		mt->accuracy.x = mode[0] - '0';
		mt->accuracy.y = mode[2] - '0';

		if ((mt->accuracy.x == 0) || (mt->accuracy.y == 0)) {
			
			fprintf(stderr, "display-monotext: Illegal "
				"accuracy value '%s'.\n", mode);
			return -1;
		}

		return EOK;
	}
		
	fprintf(stderr, "display-monotext: Bad mode string '%s'.\n", 
		mode);

	return -1;
}


/*
 * We are guaranteed to have been checked already...
 */

int GGIdlinit(ggi_visual *vis, const char *args)
{
	MonotextHook *mt;

	char buf[256];
	char target[512];
	char *s;


	DPRINT("display-monotext: GGIdlinit start.\n");

	VIS_FD(vis) = -1;

	if ((args == NULL) || (*args == 0)) {
		fprintf(stderr, "display-monotext: needs the real target "
			"as argument.\n");
		return -1;
	}

	mt = VIS_PRIVATE(vis) = malloc(sizeof(MonotextHook));

	if (mt == NULL) {
		fprintf(stderr, "display-monotext: Out of memory.\n");
		return -1;
	}


	/* set defaults */

	mt->parent_gt = GT_TEXT16;
	mt->flags = 0;
	mt->sync_process = 0;
	mt->accuracy.x = mt->accuracy.y = 1;
	mt->squish.x = mt->squish.y = 1;
	

	/* handle mode string (e.g. '2x2') */

	s = buf;

	while (*args && (*args != ':')) {
		*s++ = *args++;
	}
	
	*s = 0;

	if (*args == ':') {
		args++;
	}
	
	if ((buf[0] == 0) || (strcmp(buf, "*") == 0)) {

		/* no mode string specified */

	} else {
		if (parse_mode(mt, buf) < 0) {
			/* error occurred */
			free(mt);
			return -1;
		}
	}


	/* open the parent visual */

	DPRINT("display-monotext: opening target: %s\n", args);

	if (_GGIparsetarget((char *) args, target) == NULL) {
		/* error occurred */
		free(mt);
		return -1;
	}

	if (*target == 0) {
		fprintf(stderr, "display-monotext: missing target.\n");
		free(mt);
		return -1;
	}

	mt->parent = ggiOpen(target, NULL);

	if (mt->parent == NULL) {
		fprintf(stderr, "display-monotext: Failed to open "
			"target: %s\n", target);
		free(mt);
		return -1;
	}
	
	ggiSetInfoFlags(mt->parent, GGIFLAG_ASYNC);


	/* start syncer process */

	signal(SIGPROF, SIG_IGN);

	mt->sync_process = fork();

	if (mt->sync_process < 0) {
		fprintf(stderr, "display-monotext: Fork of sync process "
			"failed.\n");
		ggiClose(mt->parent);
		free(mt);
		return -1;
	}
	
	if (mt->sync_process == 0) {
		/* we are the child */
		syncer_process(vis);
	}
	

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
	MonotextHook *mt = VIS_PRIVATE(vis);

	DPRINT("display-monotext: GGIdlcleanup start.\n");

	signal(SIGPROF, SIG_IGN);

	if (VIS_FB_LINEAR(vis) != NULL) {
		
		monotextClose(vis);

		free(VIS_FB_LINEAR(vis));
		VIS_FB_LINEAR(vis) = NULL;
		VIS_FB_LINEAR_SIZE(vis) = 0;
	}

	if (mt->parent != NULL) {
		ggiClose(mt->parent);
		mt->parent = NULL;
	}

	if (mt->sync_process > 0) {
		kill(mt->sync_process, SIGKILL);
		waitpid(mt->sync_process, NULL, WNOHANG);
		mt->sync_process = 0;
	}

	free(mt);
	VIS_PRIVATE(vis) = NULL;

	DPRINT("display-monotext: GGIdlcleanup done.\n");

	return EOK;
}

#include "ggidlinit.h"
