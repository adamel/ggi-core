/* 
 *  bezier curve drawing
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

#include <math.h>

#include "lib.h"
#include "util.h"
#include "fpoint.h"

/*--------------------------------------------------------------------------*/

/*

a bezier curve between 4 points is defined by 

x(t) = c*t^3 + b*t^2 + a*t + x1
y(t) = f*t^3 + e*t^2 + d*t + y1

with

x2 = x1 + a / 3
y2 = y1 + d / 3
x3 = (a + b) / 3
y3 = (d + e) / 3
x4 = x1 + a + b + c
y4 = y1 + d + e + f

*/

static void	bezier(ggi_visual_t vis, int x1, int y1, int x2, int y2, 
			int x3, int y3, int x4, int y4)
{
	int		x, y, x0, y0;
	fpoint	a, b, c, d, e, f;
	fpoint	t, tinc;
	void 	(*line)(ggi_visual_t, int, int, int, int) 
		= GGI2D_FUNC(vis)->line;

	a = FPNewInt(3*(x2-x1));	d = FPNewInt(3*(y2-y1));
	b = FPNewInt(3*(x3-x2))-a;	e = FPNewInt(3*(y3-y2))-d;
	c = FPNewInt(x4-x1)-b-a;	f = FPNewInt(y4-y1)-e-d;
	x = abs(FPInt(b+3*c));	y = abs(FPInt(e+3*f));
	if (x < abs(FPInt(b))) x = abs(FPInt(b));
	if (y < abs(FPInt(e))) y = abs(FPInt(e));
	t = (x < y) ? FPNewFloat(sqrt(y)) : FPNewFloat(sqrt(x));
	if (!t) t = FP_ONE;
	tinc = FPDiv(FP_ONE,t);
	t = FP_ZERO; x0 = x1; y0 = y1;
	while (t <= 1) {
		x = FPRound( FPMul( FPMul( FPMul(c,t)+b, t)+a, t)) + x1;
		y = FPRound( FPMul( FPMul( FPMul(f,t)+e, t)+d, t)) + y1;
		line(vis, x0, y0, x, y);
		x0 = x; y0 = y; t += tinc;
	}
}

static void	bezier_st(ggi_visual_t vis, int x1, int y1, int x2, int y2, 
		int x3, int y3, int x4, int y4)
{
	int	append = GGI2D_GC_APPEND(vis);
	if (!append)	ggiSetAppendMode(vis, GGI_ON);
	bezier(vis, x1, y1, x2, y2, x3, y3, x4, y4);
	if (!append)	ggiSetAppendMode(vis, GGI_OFF);
}

static void	bezier_aa(ggi_visual_t vis, int x1, int y1, int x2, int y2, 
		int x3, int y3, int x4, int y4)
{
	float	x, y, x0, y0;
	float	a, b, c, d, e, f;
	float	t, tinc;
	void 	(*linef)(ggi_visual_t, ggi_float, ggi_float, ggi_float, ggi_float) 
		= GGI2D_FUNC(vis)->linef;

	a = 3*(x2-x1);	d = 3*(y2-y1);
	b = 3*(x3-x2)-a;	e = 3*(y3-y2)-d;
	c = x4-x1-b-a;	f = y4-y1-e-d;
	x = fabs(b+3*c);	y = fabs(e+3*f);
	if (x < fabs(b)) x = fabs(b);
	if (y < fabs(e)) y = fabs(e);
	t = (x < y) ? sqrt(y) : sqrt(x);
	if (!t) t = 1.0;
	tinc = 1 / t; t = 0.0; 
	x0 = x1; y0 = y1;
	while (t <= 1) {
		x = (((c*t+b)*t)+a)*t + x1;
		y = (((f*t+e)*t)+d)*t + y1;
		linef(vis, x0, y0, x, y);
		x0 = x; y0 = y; t += tinc;
	}
}

static void	bezier_st_aa(ggi_visual_t vis, int x1, int y1, int x2, int y2, 
		int x3, int y3, int x4, int y4)
{
	int	append = GGI2D_GC_APPEND(vis);
	if (!append)	ggiSetAppendMode(vis, GGI_ON);
	bezier_aa(vis, x1, y1, x2, y2, x3, y3, x4, y4);
	if (!append)	ggiSetAppendMode(vis, GGI_OFF);
}
		
void	(*GGINAME(bezier)[4])(ggi_visual_t vis, int x1, int y1, int x2, int y2, 
			int x3, int y3, int x4, int y4) =
{
	bezier,
	bezier_st,
	bezier_aa,
	bezier_st_aa
};

/*----------------------------------------------------------------------*/
