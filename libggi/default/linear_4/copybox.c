/* $Id$
******************************************************************************

   Graphics library for GGI. Pixels.

   Copyright (C) 1997 Jason McMullan   [jmcc@ggi-project.org]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <string.h>

#include "lin4lib.h"

/*****************************************/
/* 4-bpp screen->screen rectangular copy */
/*****************************************/

int GGI_lin4_copybox(ggi_visual *vis,int x,int y,int w,int h,int nx,int ny)
{
	uint8 *obox,*nbox;
	int linew=LIBGGI_FB_W_STRIDE(vis);
	int line;
	int left, right;
	
	CHECKXYWH(vis,x,y,w,h);
	CHECKXYWH(vis,nx,ny,w,h);
	
	/* if x is odd, left pixel dangles. */
	/* if x is odd and w is even, right dangles. */
	/* if x is even and w is odd, right dangles. */

	left  = (x & 0x01);
	right = (x ^ w) & 0x01;
	w -= left + right;
	
	if (ny < y) {

		obox=(uint8 *)(LIBGGI_CURWRITE(vis))+y*linew+(x>>1);
		nbox=(uint8 *)(LIBGGI_CURWRITE(vis))+ny*linew+(nx>>1);
		if (left) {
			nbox++; obox++;
		}
		for (line=0;line<h;line++,obox+=linew,nbox+=linew) {
			
			if (left)
				*(nbox-1) = (*(nbox-1) & 0xF0) | *(obox-1);
			
			memmove(nbox,obox,w>>1);
			
			if (right)
				*(nbox+w) = (*(nbox+w) & 0x0F) | (*(obox+w) << 4);
		}
		
	} else {
		obox=(uint8 *)(LIBGGI_CURWRITE(vis))+(y+h-1)*linew+(x>>1);
		nbox=(uint8 *)(LIBGGI_CURWRITE(vis))+(ny+h-1)*linew+(nx>>1);
		if (left) {
			nbox++; obox++;
		}
		for (line=0;line<h;line++,obox-=linew,nbox-=linew) {

			if (left)
				*(nbox-1) = (*(nbox-1) & 0xF0) | *(obox-1);
			
			memmove(nbox,obox,w>>1);
			
			if (right)
				*(nbox+w) = (*(nbox+w) & 0x0F) | (*(obox+w) << 4);
		}
	}
	return 0;
}
