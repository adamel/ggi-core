/* $Id$
*****************************************************************************

   LibGGI DirectX target - Mode management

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

#include <string.h>

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/directx.h>

#include "ddinit.h"


int GGI_directx_setmode(ggi_visual * vis, ggi_mode * mode)
{
	directx_priv *priv = LIBGGI_PRIVATE(vis);
	int ret;
#if 0
	char libname[256], libargs[256];
	int id;
	int i;
#endif

	ret = GGI_directx_checkmode(vis, mode);
	if (ret) {
		return ret;
	}

	/* Fill in ggi_pixelformat */
	memset(LIBGGI_PIXFMT(vis), 0, sizeof(ggi_pixelformat));
	LIBGGI_PIXFMT(vis)->depth = GT_DEPTH(mode->graphtype);
	LIBGGI_PIXFMT(vis)->size = GT_SIZE(mode->graphtype);


	switch (mode->graphtype) {
	case GT_AUTO:
		break;

	case GT_8BIT:
		LIBGGI_PIXFMT(vis)->blue_mask = ((1 << 5) - 1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1 << 5) - 1) << 5;
		LIBGGI_PIXFMT(vis)->red_mask = ((1 << 5) - 1) << (5 + 5);

		priv->BPP = 1;
		break;

	case GT_15BIT:
		LIBGGI_PIXFMT(vis)->blue_mask = ((1 << 5) - 1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1 << 5) - 1) << 5;
		LIBGGI_PIXFMT(vis)->red_mask = ((1 << 5) - 1) << (5 + 5);

		priv->BPP = 2;
		break;

	case GT_16BIT:
		LIBGGI_PIXFMT(vis)->blue_mask = ((1 << 5) - 1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1 << 6) - 1) << 5;
		LIBGGI_PIXFMT(vis)->red_mask = ((1 << 5) - 1) << (5 + 6);

		priv->BPP = 2;
		break;

	case GT_24BIT:
		LIBGGI_PIXFMT(vis)->blue_mask = ((1 << 8) - 1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1 << 8) - 1) << 8;
		LIBGGI_PIXFMT(vis)->red_mask = ((1 << 8) - 1) << (8 + 8);

		priv->BPP = 3;
		break;

	case GT_32BIT:
		LIBGGI_PIXFMT(vis)->blue_mask = ((1 << 8) - 1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1 << 8) - 1) << 8;
		LIBGGI_PIXFMT(vis)->red_mask = ((1 << 8) - 1) << (8 + 8);

		priv->BPP = 4;
		break;
	default:
		LIBGGI_ASSERT(0, "DirectX: Illegal mode!");
	}
	_ggi_build_pixfmt(LIBGGI_PIXFMT(vis));

	DXChangeMode(priv, mode->visible.x, mode->visible.y, priv->BPP * 8);

	vis->d_frame_num = 0;
	vis->r_frame_num = 0;
	vis->w_frame_num = 0;
	vis->d_frame_num = 0;

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));

	/* Drawing functions */
	/* pixels */
	vis->opdraw->drawpixel_nc = GGI_directx_drawpixel;
	vis->opdraw->drawpixel = GGI_directx_drawpixel;
	vis->opdraw->putpixel_nc = GGI_directx_putpixel;
	vis->opdraw->putpixel = GGI_directx_putpixel;
	vis->opdraw->getpixel = GGI_directx_getpixel;
	/* lines */
	vis->opdraw->drawline = GGI_directx_drawline;

	ggiIndicateChange(vis, GGI_CHG_APILIST);

	return 0;
}


int GGI_directx_checkmode(ggi_visual * vis, ggi_mode * tm)
{
	return 0;
}


int GGI_directx_getmode(ggi_visual * vis, ggi_mode * tm)
{
	LIBGGI_APPASSERT(vis != NULL, "directx: GGIgetmode: Visual == NULL");

	/* We assume the mode in the visual to be OK */
	memcpy(tm, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}

int
GGI_directx_flush(ggi_visual * vis, int x, int y, int w, int h, int tryflag)
{
	return 0;
}
