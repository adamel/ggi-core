/* 
 *  circle drawing
 *
 *  Copyright (C) 1998 Thomas Tanner. See CREDITS for details.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 */

#include "lib.h"
#include "util.h"

/*----------------------------------------------------------------------*/

static void	drawCircle(ggi_visual_t vis, int x, int y, uint r)
{
	void 	(*drawPixel)(ggi_visual_t, int, int) 
		= GGI2D_FUNC(vis)->drawPixel;

#define PLOT(x, y)		drawPixel(vis, x, y)

#include "template/circle.h"
}

static void	drawCircle_st(ggi_visual_t vis, int x, int y, uint r)
{
}

static void	drawCircle_aa(ggi_visual_t vis, int x, int y, uint r)
{
	GGINAME(drawEllipse)[1](vis, x, y, r, r);
}

static void	drawCircle_st_aa(ggi_visual_t vis, int x, int y, uint r)
{
	GGINAME(drawEllipse)[3](vis, x, y, r, r);
}

static void	fillCircle(ggi_visual_t vis, int x, int y, uint r)
{
	void 	(*scanline)(ggi_visual_t, int, int, int) 
		= GGI2D_FUNC(vis)->scanline;

#define SCANLINE(x1, x2, y)	scanline(vis, x1, x2, y)
#define FILL

#include "template/circle.h"
}

static void	fillCircle_aa(ggi_visual_t vis, int x, int y, uint r)
{
	GGINAME(fillEllipse)[1](vis, x, y, r, r);
}

void	(*GGINAME(drawCircle)[4])(ggi_visual_t vis, int x, int y, uint r) =
{
	drawCircle,
	drawCircle_st,
	drawCircle_aa,
	drawCircle_st_aa
};

void	(*GGINAME(fillCircle)[2])(ggi_visual_t vis, int x, int y, uint r) =
{
	fillCircle,
	fillCircle_aa
};

/*----------------------------------------------------------------------*/
