/* $Id$
***************************************************************************

   Display-sub

   Copyright (C) 1998 Andreas Beck    [becka@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>
#include "SubVisual.h"

int GGIdlinit(ggi_visual *vis,const char *args)
{
	SubHook *subinfo;

	LIBGGI_FD(vis)=-1;

	if (! args) {
	
		fprintf(stderr,"display-multi needs pointer to real visual as argument.\n");
		return -1;
	}

	LIBGGI_PRIVATE(vis)=subinfo=_ggi_malloc(sizeof(SubHook));
	LIBGGI_GC(vis)=_ggi_malloc(sizeof(ggi_gc));

	subinfo->parent=NULL;
	/* Hack to work around a bug in gcc 2.8.1 */
	{
		void *tmpptr = subinfo->parent;
		sscanf(args,"%p",&tmpptr);
		subinfo->parent = tmpptr;
	}
	subinfo->position.x=subinfo->position.y=0;
	subinfo->botright.x=subinfo->botright.y=0;

	/* Has mode management */
	vis->opdisplay->getmode=GGIgetmode;
	vis->opdisplay->setmode=GGIsetmode;
	vis->opdisplay->checkmode=GGIcheckmode;
	vis->opdisplay->flush=GGIflush;                                 
	vis->opdisplay->getapi=GGIgetapi;
	vis->opdisplay->setflags=GGIsetflags;

	vis->opdisplay->eventpoll=GGIeventpoll;
	vis->opdisplay->eventread=GGIeventread;

	vis->opdraw->fillscreen=GGIfillscreen;

	vis->opdraw->setorigin=GGIsetorigin;

	vis->opdraw->putc=GGIputc;
	vis->opdraw->puts=GGIputs;

	vis->opdraw->drawpixel_nc=GGIdrawpixel;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->putpixel_nc=GGIputpixel;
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
	free(LIBGGI_GC(vis));

	return 0;
}

#include <ggi/internal/ggidlinit.h>
