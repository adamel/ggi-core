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

mansync_hook mansync_aa_hook_with_a_clashpreventing_name = { NULL, 0, 0 };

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
	
	nrvisuals = ++mansync_aa_hook_with_a_clashpreventing_name.nrvisuals;
	if ((mansync_aa_hook_with_a_clashpreventing_name.visuals =
		realloc(mansync_aa_hook_with_a_clashpreventing_name.visuals,
			sizeof(ggi_visual*)*nrvisuals)) == NULL)
		return GGI_DL_ERROR;
	mansync_aa_hook_with_a_clashpreventing_name.visuals[nrvisuals-1] = vis;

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
	ggiFlush(vis);

	/* FIXME !!! */
	if ((aainfo=LIBGGI_PRIVATE(vis)) != NULL)
	{
		int i;
		int nrvisuals = mansync_aa_hook_with_a_clashpreventing_name.nrvisuals;
		if (aainfo->context)
		{
			aa_uninitmouse(aainfo->context);
			aa_uninitkbd(aainfo->context);
			aa_close(aainfo->context);
		}
		if(aainfo->colormap)
			free(aainfo->colormap);
		
		for (i = 0; i < nrvisuals; i++) {
			if (mansync_aa_hook_with_a_clashpreventing_name.visuals[i] == vis) {
				i++;
				while (i < nrvisuals) {
					memcpy(mansync_aa_hook_with_a_clashpreventing_name.visuals[i-1],
						mansync_aa_hook_with_a_clashpreventing_name.visuals[i],
						sizeof(ggi_visual *));
					i++;
				}
				mansync_aa_hook_with_a_clashpreventing_name.nrvisuals--;
				realloc(mansync_aa_hook_with_a_clashpreventing_name.visuals,
				sizeof(ggi_visual*)*(nrvisuals-1));
			}
		}


		free(LIBGGI_PRIVATE(vis));
	}
	
	return 0;
}

#include "ggidlinit.h"
