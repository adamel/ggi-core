/* $Id$
***************************************************************************

   Generic Banked 8,16,32Bpp MMAP Graphics library for GGI. Pixels.

   Copyright (C) 1997 Brian S. Julin   [bri@forcade.calyx.com]
   Copyright (C) 1997 Jason McMullan   [jmcc@ggi-project.org]
   Copyright (C) 1995 Andreas Beck     [becka@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>
#include "linmm_banked.h"

/*******************************/
/* draw/get/put a single pixel */
/*******************************/

int GGIdrawpixel(ggi_visual *vis,int x,int y)
{
        /* This already clips right */
	CHECKXY(vis,x,y);

	/* Supports only 8, 16, 32 bit modes -- 
	   impossible to pixel nonaligned */ 
	memcpy(BANKFB + ((y * LIBGGI_FB_WIDTH(vis) + x) << LOGBYTPP),
	       &LIBGGI_GC_FGCOLOR(vis), (1 << LOGBYTPP));

	return 0;
}

int GGIdrawpixel_nc(ggi_visual *vis,int x,int y)
{
	/* Supports only 8, 16, 32 bit modes -- 
	   impossible to pixel nonaligned */ 
	memcpy(BANKFB + ((y * LIBGGI_FB_WIDTH(vis) + x) << LOGBYTPP),
	       &LIBGGI_GC_FGCOLOR(vis), (1 << LOGBYTPP));

	return 0;
}

int GGIputpixel_nc(ggi_visual *vis,int x, int y, ggi_pixel color)
{ 
	/* Supports only 8, 16, 32 bit modes -- 
	   impossible to pixel nonaligned */ 
	memcpy(BANKFB + ((y * LIBGGI_FB_WIDTH(vis) + x) << LOGBYTPP),
	       &color, (1 << LOGBYTPP));

	return 0;
}

int GGIputpixel(ggi_visual *vis,int x, int y, ggi_pixel color)
{ 
	CHECKXY(vis,x,y);

	/* Supports only 8, 16, 32 bit modes -- 
	   impossible to pixel nonaligned */ 
	memcpy(BANKFB + ((y * LIBGGI_FB_WIDTH(vis) + x) << LOGBYTPP),
	       &color, (1 << LOGBYTPP));

	return 0;
}

int GGIgetpixel(ggi_visual *vis,int x,int y,ggi_pixel *pixel)
{ 
	/* Supports only 8, 16, 32 bit modes -- 
	   impossible to pixel nonaligned */
	*pixel = 0;
	memcpy(pixel, RBANKFB + ((y * LIBGGI_FB_WIDTH(vis) + x) << LOGBYTPP),
	       (1 << LOGBYTPP));

	return 0;
	
}
