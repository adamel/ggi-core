/* $Id$
******************************************************************************

   LibGGI - Millennium II acceleration for fbdev target

   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#include "m2164w.h"


int GGI_m2164w_copybox(ggi_visual *vis, int x, int y, int w, int h,
			int dstx, int dsty)
{
	uint8 *mmioaddr = FBDEV_PRIV(vis)->mmioaddr;
	int virtx = LIBGGI_VIRTX(vis);
	sint32 ar5 = virtx;
	uint32 sgn = 0;
	uint32 begin, end;

#define COPY_LEFT	1
#define COPY_UP		4

	GGIDPRINT_DRAW("GGI_m2164w_copybox() called\n");

	mga_setfg(mmioaddr, LIBGGI_MODE(vis), LIBGGI_GC(vis)->fg_color);
	mga_setclip(mmioaddr, LIBGGI_GC(vis), virtx);

	y += vis->r_frame_num*LIBGGI_VIRTY(vis);
	dsty += vis->w_frame_num*LIBGGI_VIRTY(vis);

	if (dsty > y) {
		sgn |= COPY_UP;
		y += h - 1;
		dsty += h - 1;
		ar5 = - ar5;
	}
	
	begin = end = y * virtx + x;

	w--;
	if (dstx > x) {
		sgn |= COPY_LEFT;
		begin += w;
	} else {
		end += w;
	}

	mga_out32(mmioaddr, BLTMOD_BFCOL | BOP_COPY | SHFTZERO | BITBLT
		  | (sgn ? 0 : SGNZERO), DWGCTL);
	if (sgn) {
		mga_out32(mmioaddr, sgn, SGN);
	}
	mga_out32(mmioaddr, end, AR0);
	mga_out32(mmioaddr, begin, AR3);
	mga_out32(mmioaddr, ar5, AR5);
	mga_out32(mmioaddr, ((dstx + w) << 16) | dstx, FXBNDRY);
	mga_out32(mmioaddr, (dsty << 16) | h, YDSTLEN | EXECUTE);
   
	mga_waitidle(mmioaddr);

	return 0;
}
