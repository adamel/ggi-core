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

#include "ggi-dl.h"

/* 
 * We are guaranteed to have been checked already...
 */

int GGIdlinit(ggi_visual *visual,const char *version)
{
	/* Color mapping
	 */

	visual->opcolor->mapcolor=GGImapcolor;
	visual->opcolor->unmappixel=GGIunmappixel;
	visual->opcolor->packcolors=GGIpackcolors;
	visual->opcolor->unpackpixels=GGIunpackpixels;

	/**** 2D ops ****/
	/* Positioning is not supported...
	 */

	/* Generic drawing
	 */
	visual->opdraw->fillscreen=GGIfillscreen;

	visual->opdraw->putc=GGIputc;
	visual->opdraw->puts=GGIputs;
	visual->opdraw->getcharsize=GGIgetcharsize;

	visual->opdraw->drawpixel=GGIdrawpixel;
	visual->opdraw->drawhline=GGIdrawhline;
	visual->opdraw->drawvline=GGIdrawvline;
	visual->opdraw->_drawpixel=_GGIdrawpixel;
	visual->opdraw->_drawhline=_GGIdrawhline;
	visual->opdraw->_drawvline=_GGIdrawvline;
	visual->opdraw->drawbox=GGIdrawbox;
	visual->opdraw->drawline=GGIdrawline;
	
	visual->opdraw->gethline=GGIgethline;
	visual->opdraw->getvline=GGIgetvline;
	visual->opdraw->getbox=GGIgetbox;

	visual->opdraw->puthline=GGIputhline;
	visual->opdraw->putvline=GGIputvline;
	visual->opdraw->putbox=GGIputbox;

	visual->opdraw->copybox=GGIcopybox;
	visual->opdraw->crossblit=GGIcrossblit;

	return GGI_DL_OPCOLOR|GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *visual)
{
	return 0;
}
		
#include "ggidlinit.h"
