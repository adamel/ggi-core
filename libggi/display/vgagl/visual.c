/* $Id$
***************************************************************************

   SVGAlib target vgagl helper: initialization

   Copyright (C) 1998 Marcus Sundberg   [marcus@ggi-project.org]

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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <ggi/internal/ggi-dl.h>
#include "vgaglvis.h"

int GGIdlinit(ggi_visual *visual,const char *args)
{
	if (args==NULL
		|| strncmp(args,"sVgALIb",7) != 0)
		return GGI_DL_ERROR;
	
	gl_setcontextvga(vga_getcurrentmode());

	/* Generic drawing
	 */
	visual->opdraw->drawpixel_nc=GGIdrawpixel_nc;
	visual->opdraw->drawpixel=GGIdrawpixel;
	visual->opdraw->putpixel_nc=GGIputpixel_nc;
	visual->opdraw->putpixel=GGIputpixel;
	visual->opdraw->getpixel=GGIgetpixel;

	visual->opdraw->drawhline_nc=GGIdrawhline_nc;
	visual->opdraw->drawhline=GGIdrawhline;
	visual->opdraw->gethline=GGIgethline;
	visual->opdraw->puthline=GGIputhline;

	visual->opdraw->drawvline_nc=GGIdrawvline_nc;
	visual->opdraw->drawvline=GGIdrawvline;
	visual->opdraw->getvline=GGIgetvline;
	visual->opdraw->putvline=GGIputvline;
	
	visual->opdraw->drawbox=GGIdrawbox;
	visual->opdraw->putbox=GGIputbox;
	visual->opdraw->getbox=GGIgetbox;
	visual->opdraw->fillscreen=GGIfillscreen;

	/* 
	visual->opdraw->putc=GGIputc;
	visual->opdraw->getcharsize=GGIgetcharsize;
	visual->opdraw->drawline=GGIdrawline;
	visual->opdraw->crossblit=GGIcrossblit;
	*/

	return GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *visual)
{
	return 0;
}

#include <ggi/internal/ggidlinit.h>
