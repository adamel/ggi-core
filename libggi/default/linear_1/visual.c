/* 
  Linear 1 bit graphics

  Copyright (C) 1995 Andreas Beck   [becka@ggi-project.org]
  Copyright (C) 1997 Jason McMullan  [jmcc@ggi-project.org]
  Copyright (C) 1998 Andrew Apted  [andrew@ggi-project.org]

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

#include "ggi-dl.h"


extern int HBL_putc(ggi_visual *vis, int x, int y, char c);
extern int HBR_putc(ggi_visual *vis, int x, int y, char c);


int GGIdlinit(ggi_visual *vis, const char *version)
{
	/* Color mapping 
	 */
	vis->opcolor->packcolors=GGIpackcolors;
	vis->opcolor->unpackpixels=GGIunpackpixels;

	/* Frame handling
	 */

	vis->opdraw->setreadframe=GGIsetreadframe;
	vis->opdraw->setwriteframe=GGIsetwriteframe;
	
	/* Generic drawing
	 */
	vis->opdraw->getcharsize=GGIgetcharsize;
	/* puts is inherited from the generic stubs */

	if (LIBGGI_GT(vis) & GT_SUB_HIGHBIT_RIGHT) {
		vis->opdraw->putc = HBR_putc;
	} else {
		vis->opdraw->putc = HBL_putc;
	}

	vis->opdraw->drawpixel_nc=GGIdrawpixel_nc;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->putpixel_nc=GGIputpixel_nc;
	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->getpixel=GGIgetpixel;

	vis->opdraw->drawhline_nc=GGIdrawhline_nc;
	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->puthline=GGIputhline;
	vis->opdraw->gethline=GGIgethline;

	vis->opdraw->drawvline_nc=GGIdrawvline_nc;
	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->putvline=GGIputvline;
	vis->opdraw->getvline=GGIgetvline;

	/* Not implemented yet:
	 *   vis->opdraw->copybox=GGIcopybox; 
	 */

	return GGI_DL_OPCOLOR | GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return 0;
}
		
#include "ggidlinit.h"
