/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@hp.rz.uni-duesseldorf.de
   Copyright (C) 1997 Jason McMullan - jmcc@cs.cmu.edu

   If you do any modifications, I would like you to send diffs to me
   to allow for collecting a more and more complete set of drivers and
   to improve existing ones.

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
#include <stdlib.h>
#include <signal.h>

#include "aavisual.h"
#include "../common/mansync.inc"

/* 
 * We are guaranteed to have been checked already...
 */

int GGIdlinit(ggi_visual *vis,const char *args)
{
	struct AAhooks *aainfo;
	int nrvisuals;

	DPRINT("AA-lib starting.\n");
	
	LIBGGI_PRIVATE(vis)=aainfo=malloc(sizeof(struct AAhooks));
	if (LIBGGI_PRIVATE(vis)==NULL)
		return GGI_DL_ERROR;

	aainfo->context=0;
	aainfo->colormap=NULL;
	aainfo->isasync=1;  /* Yes, this SHOULD be initialized to 1. */
	
	/* Get options from environment variable AAOPTS */
	if(!aa_parseoptions(NULL, NULL, NULL, NULL))
		fprintf(stderr, "display-aa: warning: parsing AAOPTS failed\n");

#ifdef MANSYNC_CHILD
	MANSYNC_CHILD_INIT(vis);
#endif

	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 10) {
		/* Has mode management */
		vis->opdisplay->flush=GGIflush;
		vis->opdisplay->getmode=GGIgetmode;
		vis->opdisplay->setmode=GGIsetmode;
		vis->opdisplay->checkmode=GGIcheckmode;
		vis->opdisplay->getapi =GGIgetapi;
	}

	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 15) {
		/* Has Event management */
		vis->opdisplay->eventpoll=GGIeventpoll;
		vis->opdisplay->eventread=GGIeventread;
	}

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct AAhooks *aainfo;

	/* prevents a soon-to-be unloaded function from being called */
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	/* FIXME !!! */
	if ((aainfo=LIBGGI_PRIVATE(vis)) != NULL)
	{
		if (aainfo->context)
		{
			aa_uninitmouse(aainfo->context);
			aa_uninitkbd(aainfo->context);
			aa_close(aainfo->context);
		}
		if(aainfo->colormap)
			free(aainfo->colormap);
		
#ifdef MANSYNC_CHILD
		MANSYNC_CHILD_DEINIT(vis);
#endif

		free(LIBGGI_PRIVATE(vis));
	}
	
	return 0;
}

#include "ggidlinit.h"
