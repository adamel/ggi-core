/* 
   Graphics library for GGI.

   Copyright (C) 1998 Andreas Beck - andreas.beck@ggi-project.org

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
#include <string.h>

#include "ggi-dl.h"
#include "SubVisual.h"

/* 
 * We are guaranteed to have been checked already...
 */

int GGIdlinit(ggi_visual *vis,const char *args)
{
	SubHook *subinfo;

	LIBGGI_FD(vis)=-1;

	if (! args) {
	
		fprintf(stderr,"display-multi needs pointer to real visual as argument.\n");
		return -1;
	}

	LIBGGI_PRIVATE(vis)=subinfo=malloc(sizeof(SubHook));

	subinfo->parent=NULL;
	sscanf(args,"%p",&subinfo->parent);
	subinfo->position.x=subinfo->position.y=0;
	subinfo->botright.x=subinfo->botright.y=0;

	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 10) {
		/* Has mode management */
		vis->opdisplay->getmode=GGIgetmode;
		vis->opdisplay->setmode=GGIsetmode;
		vis->opdisplay->checkmode=GGIcheckmode;
                vis->opdisplay->flush=GGIflush;                                 
		vis->opdisplay->setflags=GGIsetflags;
	}
	if (GGI_VERSION_FUNCS(vis->opdisplay->version) >= 15) {
		/* Has event management */
		vis->opdisplay->eventpoll=GGIeventpoll;
		vis->opdisplay->eventread=GGIeventread;
	}

	vis->opdraw->fillscreen=GGIfillscreen;

	vis->opdraw->setorigin=GGIsetorigin;

	vis->opdraw->putc=GGIputc;
	vis->opdraw->puts=GGIputs;

	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->getpixel=GGIgetpixel;

	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->puthline=GGIputhline;
	vis->opdraw->gethline=GGIgethline;

	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->putvline=GGIputvline;
	vis->opdraw->getvline=GGIgetvline;

	vis->opdraw->drawbox=GGIdrawbox;
	vis->opdraw->putbox=GGIputbox;
	vis->opdraw->getbox=GGIgetbox;

	vis->opdraw->drawline=GGIdrawline;
	vis->opdraw->copybox=GGIcopybox;

	vis->opdraw->crossblit=GGIcrossblit;

	vis->opcolor->getgamma=GGIgetgamma;                                  
	vis->opcolor->setgamma=GGIsetgamma;                                  
	vis->opcolor->getgammamap=GGIgetgammamap;                            
	vis->opcolor->setgammamap=GGIsetgammamap;                            

	vis->opcolor->mapcolor=GGImapcolor;                                  
	vis->opcolor->unmappixel=GGIunmappixel;                              
	vis->opcolor->setpalvec=GGIsetpalvec;                                
	vis->opcolor->getpalvec=GGIgetpalvec;                                

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	free(LIBGGI_PRIVATE(vis));

	return 0;
}

#include "ggidlinit.h"
