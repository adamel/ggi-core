/* 
   Graphics library for GGI. 
   Palette driver for SVGAlib.

   Copyright (C) 1998 Steve Cheng <steve@ggi-project.org>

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
#include "tilevisual.h"

ggi_pixel GGImapcolor(ggi_visual *vis,ggi_color *col)
{
	return ggiMapColor(((struct TileHooks *)LIBGGI_PRIVATE(vis))->vislist[0], col);
}

int GGIunmappixel(ggi_visual *vis,ggi_pixel pixel,ggi_color *col)
{
	return ggiUnmapPixel(((struct TileHooks *)LIBGGI_PRIVATE(vis))->vislist[0], pixel, col);
}

int GGIsetpalvec(ggi_visual *vis,int start,int len,ggi_color *colormap)
{
	struct TileHooks *tilehook = LIBGGI_PRIVATE(vis);
	int i;
	for(i = 0; i<tilehook->numvis; i++)
		if(ggiSetPaletteVec(tilehook->vislist[i], start, len, colormap))
			return -1;

	return 0;
}

int GGIgetpalvec(ggi_visual *vis,int start,int len,ggi_color *colormap)
{
	return ggiGetPaletteVec(((struct TileHooks *)LIBGGI_PRIVATE(vis))->vislist[0], start, len, colormap);
}
