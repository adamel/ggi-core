/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@hp.rz.uni-duesseldorf.de
   Copyright (C) 1997 Jason McMullan - jmcc@cs.cmu.edu
   Copyright (C) 1998 MenTaLguY - mentalg@geocities.com	
   Copyright (C) 1998 Andrew Apted - andrew@ggi-project.org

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

#define PIXEL_ADDR(vis, x, y)  \
        ((uint16 *) LIBGGI_FB_LINEAR(vis) + y*LIBGGI_FB_WIDTH(vis) + x)

int GGIputc(ggi_visual *vis, int x, int y, char c)
{
	CHECKXY(vis, x, y);

	*PIXEL_ADDR(vis, x, y) = 
		((LIBGGI_GC_BGCOLOR(vis) & 0x0f00) << 4) |
		 (LIBGGI_GC_FGCOLOR(vis) & 0x0f00) | (c & 0xff);

	return 0;
}

int GGIputs(ggi_visual *vis, int x, int y, const char *str)
{
	if ((y <  LIBGGI_GC(vis)->cliptl.y) ||
	    (y >= LIBGGI_GC(vis)->clipbr.y)) {

		return 0;
	}

	for (; *str; str++, x++) {
		if ((x >= LIBGGI_GC(vis)->cliptl.x) &&
		    (x <  LIBGGI_GC(vis)->clipbr.x)) {

			if (ggiPutc(vis, x, y, *str) < 0) {
				return -1;
			}
		}
	}

	return 0;
}
