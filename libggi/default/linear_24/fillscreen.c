/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@hp.rz.uni-duesseldorf.de
   Copyright (C) 1997 Jason McMullan - jmcc@cs.cmu.edu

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

#include <string.h>

#include "ggi-dl.h"

/*************************************/
/* fill (erase) the (virtual) screen */
/*************************************/

int GGIfillscreen(ggi_visual *vis)
{
  	if (LIBGGI_GC(vis)->cliptl.x==0 &&
	    LIBGGI_GC(vis)->cliptl.y==0 &&
	    LIBGGI_GC(vis)->clipbr.x==LIBGGI_FB_WIDTH(vis) &&
	    LIBGGI_GC(vis)->clipbr.y==LIBGGI_FB_HEIGHT(vis))
	  {
		  int col[3];
		  ggi_uint *buf=LIBGGI_FB_LINEAR(vis);
		  int len=(LIBGGI_FB_WIDTH(vis)*LIBGGI_FB_HEIGHT(vis)+3)>>2,i;
		  unsigned char *colp=(unsigned char *)col;
		  for (i=0;i<4;i++) {
			  *colp++=(LIBGGI_GC_FGCOLOR(vis))&0xFF;
			  *colp++=(LIBGGI_GC_FGCOLOR(vis)>>8)&0xFF;
			  *colp++=(LIBGGI_GC_FGCOLOR(vis)>>16)&0xFF;
		  };
		  while(len--) {
			  *buf++=col[0];
			  *buf++=col[1];
			  *buf++=col[2];
		  };
	  }
	else
		ggiDrawBox(vis, LIBGGI_GC(vis)->cliptl.x,LIBGGI_GC(vis)->cliptl.y,
				LIBGGI_GC(vis)->clipbr.x,LIBGGI_GC(vis)->clipbr.y);
	return 0;
}
