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


int GGI_m2164w_drawbox(ggi_visual *vis, int x, int y, int w, int h)
{
	uint8 *mmioaddr = FBDEV_PRIV(vis)->mmioaddr;
	ggi_gc *gc = LIBGGI_GC(vis);

	GGIDPRINT_DRAW("GGI_m2164w_drawbox(%d, %d, %d, %d) called\n",
		       x, y, w, h);

	mga_waitidle(mmioaddr);

	if (M2164W_PRIV(vis)->oldgcversion != gc->version) {
		mga_setfg(mmioaddr, LIBGGI_MODE(vis), gc->fg_color);
		mga_setclip(mmioaddr, gc, LIBGGI_VIRTX(vis));
		M2164W_PRIV(vis)->oldgcversion = gc->version;
	}

	if (w > 0 && h > 0) {	/* 0 width is not OK! */
		y += vis->w_frame_num*LIBGGI_VIRTY(vis);

		mga_out32(mmioaddr, ((x + w) << 16) | x, FXBNDRY);
		mga_out32(mmioaddr, (y << 16) | h, YDSTLEN);
		mga_out32(mmioaddr,
			  BOP_COPY | SHFTZERO | SGNZERO | ARZERO | SOLID |
			  ATYPE_BLK | OP_TRAP,
			  DWGCTL | EXECUTE);
   
		vis->accelactive = 1;
	}

	return 0;
}


int GGI_m2164w_fillscreen(ggi_visual *vis)
{
	uint8 *mmioaddr = FBDEV_PRIV(vis)->mmioaddr;
	ggi_gc *gc = LIBGGI_GC(vis);
	int virtx = LIBGGI_VIRTX(vis);
	int virty = LIBGGI_VIRTY(vis);
	int y;

	GGIDPRINT_DRAW("GGI_m2164w_fillscreen() called\n");

	mga_waitidle(mmioaddr);

	if (M2164W_PRIV(vis)->oldgcversion != gc->version) {
		mga_setfg(mmioaddr, LIBGGI_MODE(vis), gc->fg_color);
		mga_setclip(mmioaddr, gc, LIBGGI_VIRTX(vis));
		M2164W_PRIV(vis)->oldgcversion = gc->version;
	}

	GGIDPRINT_DRAW("GGI_m2164w_fillscreen() set clipping\n");

	y = vis->w_frame_num*LIBGGI_VIRTY(vis);

	mga_out32(mmioaddr, ((0 + virtx) << 16) | 0, FXBNDRY);
	mga_out32(mmioaddr, (0 << 16) | virty, YDSTLEN);
	mga_out32(mmioaddr, 0x000C7804, DWGCTL | EXECUTE);

	GGIDPRINT_DRAW("GGI_m2164w_fillscreen() did fill\n");
	
	vis->accelactive = 1;

	return 0;
}
