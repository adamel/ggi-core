/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@ggi-project.org
   Copyright (C) 1997 Jason McMullan - jmcc@ggi-project.org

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

void _GGIfreedbs(ggi_visual *vis) {
	int i;

	for (i=LIBGGI_APPLIST(vis)->num-1; i >= 0; i--) {
		_ggi_db_del_buffer(LIBGGI_APPLIST(vis), i);
	}
}

int GGIdlinit(ggi_visual *vis,const char *args)
{
	struct AAhooks *aainfo;

	DPRINT("AA-lib starting.\n");
	
	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	LIBGGI_PRIVATE(vis)=aainfo=_ggi_malloc(sizeof(struct AAhooks));

	aainfo->lock=0;
	aainfo->context=0;
	aainfo->colormap=NULL;
	aainfo->isasync=1;  /* Yes, this SHOULD be initialized to 1. */
	
	/* Get options from environment variable AAOPTS */
	if(!aa_parseoptions(NULL, NULL, NULL, NULL))
		fprintf(stderr, "display-aa: warning: parsing AAOPTS failed\n");

#ifdef MANSYNC_CHILD
	MANSYNC_CHILD_INIT(vis);
#endif

	/* Has mode management */
	vis->opdisplay->flush=GGIflush;
	vis->opdisplay->getmode=GGIgetmode;
	vis->opdisplay->setmode=GGIsetmode;
	vis->opdisplay->checkmode=GGIcheckmode;
	vis->opdisplay->getapi =GGIgetapi;

	/* Has Event management */
	vis->opdisplay->eventpoll=GGIeventpoll;
	vis->opdisplay->eventread=GGIeventread;
	vis->opdisplay->seteventmask=GGIseteventmask;

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct AAhooks *aainfo;

	/* prevents a soon-to-be unloaded function from being called */
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	_GGIfreedbs(vis);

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
	
	free(LIBGGI_GC(vis));

	return 0;
}

#include "ggidlinit.h"
