/* $Id$
*****************************************************************************

   LibGGI DirectX target - Pixel functions

   Copyright (C) 1999 John Fortin	[fortinj@ibm.net]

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

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/directx.h>

#include "ddinit.h"


int
GGI_directx_drawpixel(ggi_visual * vis, int x, int y)
{
#if 0
	GGIDPRINT_DRAW("display-directx: drawpixel(%d, %d)\n", x, y);
#endif
	DDPutPixel(DIRECTX_PRIV(vis), x, y, LIBGGI_GC(vis)->fg_color);

	return 0;
}

int
GGI_directx_putpixel(ggi_visual * vis, int x, int y, ggi_pixel pix)
{
#if 0
	GGIDPRINT_DRAW("display-directx: putpixel(%d, %d, %d)\n", x, y, pix);
#endif
	DDPutPixel(DIRECTX_PRIV(vis), x, y, pix);

	return 0;
}

int
GGI_directx_getpixel(ggi_visual * vis, int x, int y, ggi_pixel *pix)
{
	DXGetPixel(DIRECTX_PRIV(vis), x, y, pix);

	return 0;
}
