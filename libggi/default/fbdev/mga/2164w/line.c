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


int GGI_m2164w_drawline(ggi_visual *vis, int x, int y, int x2, int y2)
{
	uint8 *mmioaddr = FBDEV_PRIV(vis)->mmioaddr;
	ggi_gc *gc = LIBGGI_GC(vis);

	GGIDPRINT_DRAW("GGI_m2164w_drawline() called\n");

	mga_waitidle(mmioaddr);

	if (M2164W_PRIV(vis)->oldgcversion != gc->version) {
		mga_setfg(mmioaddr, LIBGGI_MODE(vis), gc->fg_color);
		mga_setclip(mmioaddr, gc, LIBGGI_VIRTX(vis));
		M2164W_PRIV(vis)->oldgcversion = gc->version;
	}

	y += vis->w_frame_num*LIBGGI_VIRTY(vis);
	y2 += vis->w_frame_num*LIBGGI_VIRTY(vis);

	mga_out32(mmioaddr, x | (y << 16), XYSTRT);
	mga_out32(mmioaddr, x2 | (y2 << 16), XYEND);
	mga_out32(mmioaddr, 0x040C4803, DWGCTL | EXECUTE);

	vis->accelactive = 1;

	return 0;
}
