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
	/* Generic drawing
	 */
	visual->opdraw->putc=GGIputc;
	visual->opdraw->puts=GGIputs;
	visual->opdraw->getcharsize=GGIgetcharsize;

	visual->opdraw->putpixel=GGIputpixel;
	visual->opdraw->drawpixel=GGIdrawpixel;
	visual->opdraw->drawpixel_nc=GGIdrawpixel_nc;
	visual->opdraw->drawhline=GGIdrawhline;
	visual->opdraw->drawhline_nc=GGIdrawhline_nc;
	visual->opdraw->drawvline=GGIdrawvline;
	visual->opdraw->drawvline_nc=GGIdrawvline_nc;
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
	visual->opdraw->fillscreen=GGIfillscreen;

	return GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *visual)
{
	return 0;
}
		
#include "ggidlinit.h"
