/* 
   Graphics library for GGI.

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

int GGIputc(ggi_visual *vis, int x, int y, char c)
{
	ggi_uint col = LIBGGI_GC_FGCOLOR(vis) | LIBGGI_GC_BGCOLOR(vis);

	CHECKXY(vis, x, y);

	*(uint32 *)(((char *)LIBGGI_FB_LINEAR(vis))+((x+y*LIBGGI_FB_WIDTH(vis))<<2))=(col&0x007FFFFF)|((unsigned long)c<<24);
	return 0;
}

int GGIputs(ggi_visual *vis, int x, int y, const char *str)
{
	if ( x < (LIBGGI_GC(vis)->cliptl.x) ) {
		int i, diff;
		diff = (LIBGGI_GC(vis)->cliptl.x) - x;
		for ( i = 0 ; *str && ( i < diff ) ; i++, x++ ) {
			str++;
		}
	}

	{
		int count=0;
		if ( *str ) {
			for ( ; *str && ( x < (LIBGGI_GC(vis)->clipbr.x) )
			      ; str++, x++ )
			{
				int status;
				status = ggiPutc(vis, x, y, *str);
				if ( status == 0 ) count++;
			}
		}
		return count;
	}
}
