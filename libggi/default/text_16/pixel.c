/* 
   Graphics library for GGI. Pixels.

   Copyright (C) 1995 Andreas Beck - becka@hp.rz.uni-duesseldorf.de
   Copyright (C) 1997 Jason McMullan - jmcc@cs.cmu.edu
   Copyright (C) 1998 MenTaLguY - mentalg@geocities.com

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

int GGIdrawpixel(ggi_visual *vis, int x, int y)
{
	CHECKXY(vis,x,y);
 
	*((uint16 *)(((char *)LIBGGI_FB_LINEAR(vis))+((y*LIBGGI_FB_WIDTH(vis)+x)<<1)))=LIBGGI_GC_FGCOLOR(vis)|LIBGGI_GC_BGCOLOR(vis);

	return 0;
}

int _GGIdrawpixel(ggi_visual *vis, int x, int y)
{
	*((uint16 *)(((char *)LIBGGI_FB_LINEAR(vis))+((y*LIBGGI_FB_WIDTH(vis)+x)<<1)))=LIBGGI_GC_FGCOLOR(vis)|LIBGGI_GC_BGCOLOR(vis);

	return 0;
}

int GGIputpixel(ggi_visual *vis, int x, int y, ggi_uint col)
{ 
	CHECKXY(vis,x,y);

	*((uint16 *)(((char *)LIBGGI_FB_LINEAR(vis))+((y*LIBGGI_FB_WIDTH(vis)+x)<<1)))=col;

	return 0;
}

int GGIgetpixel(ggi_visual *vis, int x, int y, ggi_uint *pixel)
{ 
	if (pixel==NULL)
		return -1;

	CHECKXY(vis,x,y);

	*pixel=*((uint16 *)(((char *)LIBGGI_FB_LINEAR(vis))+((y*LIBGGI_FB_WIDTH(vis)+x)<<1)));

	return 0;
	
}

