/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@ggi-project.org
   Copyright (C) 1997 Jason McMullan - jmcc@ggi-project.org
   Copyright (C) 1998 Andrew Apted - andrew.apted@ggi-project.org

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

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "ggi-dl.h"

#include "multi_defs.h"

#define NO_GGIparseoptions
#include "../common/parsing.inc"


/* 
 * We are guaranteed to have been checked already...
 */

int GGIdlinit(ggi_visual *vis,const char *args)
{
	MultiHook *mm;
	char target[1024];

	LIBGGI_FD(vis)=-1;

	if (! args) {
		fprintf(stderr, "display-multi: missing target names.\n");
		return GGI_DL_ERROR;
	}

	LIBGGI_PRIVATE(vis) = mm = _ggi_malloc(sizeof(MultiHook));

	mm->vis_num  = 0;
	mm->vis_list = NULL;

	for (;;) {
		MultiVis *cur;

		args = _GGIparsetarget((char *) args, target, 1024);

		if (args == NULL) {
			/* error occurred */
			free(mm);
			return GGI_DL_ERROR;
		}
		
		cur = _ggi_malloc(sizeof(MultiVis));

		DPRINT("display-multi: opening sub #%d: %s\n", 
			mm->vis_num+1, target);

		cur->vis = ggiOpen(target, NULL);

		if (cur->vis == NULL) {
			fprintf(stderr, "display-multi: failed trying "
				"to open: %s\n", target);
			free(cur); free(mm);
			return GGI_DL_ERROR;
		}

		/* add to head */

		cur->next = mm->vis_list;
		mm->vis_list = cur;
		mm->vis_num++;
		
		while (*args && isspace(*args)) args++;

		if (*args == 0) {
			break;
		}

		if (*args != ':') {
			fprintf(stderr, "display-multi: expecting ':' "
				"between targets.\n");
			free(mm);
			return GGI_DL_ERROR;
		}

		args++;  /* skip ':' */
	}

	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	/* Has mode management */
	vis->opdisplay->getmode=GGIgetmode;
	vis->opdisplay->setmode=GGIsetmode;
	vis->opdisplay->checkmode=GGIcheckmode;
	vis->opdisplay->flush=GGIflush;                                 
	vis->opdisplay->setflags=GGIsetflags;

	/* Has event management */
	vis->opdisplay->eventpoll=GGIeventpoll;
	vis->opdisplay->eventread=GGIeventread;

	vis->opgc->gcchanged=GGIgcchanged;

	vis->opdraw->fillscreen=GGIfillscreen;
	vis->opdraw->setorigin=GGIsetorigin;

	vis->opdraw->putc=GGIputc;
	vis->opdraw->puts=GGIputs;
	vis->opdraw->getcharsize=GGIgetcharsize;

	vis->opdraw->drawpixel_nc=GGIdrawpixel;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->putpixel_nc=GGIputpixel;
	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->getpixel=GGIgetpixel;

	vis->opdraw->drawline=GGIdrawline;
	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->puthline=GGIputhline;
	vis->opdraw->gethline=GGIgethline;

	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->putvline=GGIputvline;
	vis->opdraw->getvline=GGIgetvline;

	vis->opdraw->drawbox=GGIdrawbox;
	vis->opdraw->putbox=GGIputbox;
	vis->opdraw->getbox=GGIgetbox;
	vis->opdraw->copybox=GGIcopybox;

	vis->opcolor->getgamma=GGIgetgamma;                                  
	vis->opcolor->setgamma=GGIsetgamma;                                  
	vis->opcolor->getgammamap=GGIgetgammamap;                            
	vis->opcolor->setgammamap=GGIsetgammamap;                            

	vis->opcolor->mapcolor=GGImapcolor;                                  
	vis->opcolor->unmappixel=GGIunmappixel;                              
	vis->opcolor->setpalvec=GGIsetpalvec;                                
	vis->opcolor->getpalvec=GGIgetpalvec;                                

	return GGI_DL_OPDISPLAY | GGI_DL_OPCOLOR |
	       GGI_DL_OPDRAW | GGI_DL_OPGC;
}

int GGIdlcleanup(ggi_visual *vis)
{
	MultiHook *mm = LIBGGI_PRIVATE(vis);
	MultiVis *cur;

	while (mm->vis_list != NULL) {

		/* remove head */

		cur = mm->vis_list;
		mm->vis_list = cur->next;
		mm->vis_num--;

		ggiClose(cur->vis);
		free(cur);
	}
	
	free(mm);
	free(LIBGGI_GC(vis));

	return 0;
}

#include "ggidlinit.h"
