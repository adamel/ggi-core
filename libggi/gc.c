/* 
   Graphics library for GGI. Mode management.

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

#include "internal.h"

int ggiSetGCForeground(ggi_visual *vis,ggi_pixel color)
{
	if (vis==NULL || LIBGGI_GC(vis)==NULL)
		return -1;

	LIBGGI_GC(vis)->fg_color=color;
	LIBGGI_GC(vis)->version++;

	if (vis->opgc->gcchanged != NULL)
		vis->opgc->gcchanged(vis, GGI_GCCHANGED_FG);

	return 0;
}

int ggiSetGCBackground(ggi_visual *vis,ggi_pixel color)
{
	if (vis==NULL || LIBGGI_GC(vis)==NULL)
		return -1;

	LIBGGI_GC(vis)->bg_color=color;
	LIBGGI_GC(vis)->version++;

	if (vis->opgc->gcchanged != NULL)
		vis->opgc->gcchanged(vis, GGI_GCCHANGED_BG);

	return 0;
}

int ggiGetGCForeground(ggi_visual *vis,ggi_pixel *color)
{
	if (vis==NULL || LIBGGI_GC(vis)==NULL)
		return -1;

	*color=LIBGGI_GC(vis)->fg_color;
	return 0;
}

int ggiGetGCBackground(ggi_visual *vis,ggi_pixel *color)
{
	if (vis==NULL || LIBGGI_GC(vis)==NULL)
		return -1;

	*color=LIBGGI_GC(vis)->bg_color;
	return 0;
}

int ggiSetGCClipping(ggi_visual_t vis,int left,int top,int right,int bottom)
{
	if (vis==NULL || LIBGGI_GC(vis)==NULL || LIBGGI_MODE(vis)==NULL)
		return -1;

	/* ++Andrew: Limit the clip region to the screen */

	if (left < 0) left = 0;
	if (top  < 0) top  = 0;
	if (right  > LIBGGI_MODE(vis)->virt.x) 
		right  = LIBGGI_MODE(vis)->virt.x;
	if (bottom > LIBGGI_MODE(vis)->virt.y) 
		bottom = LIBGGI_MODE(vis)->virt.y;

	LIBGGI_GC(vis)->cliptl.x = left;
	LIBGGI_GC(vis)->cliptl.y = top;
	LIBGGI_GC(vis)->clipbr.x = right;
	LIBGGI_GC(vis)->clipbr.y = bottom;
	LIBGGI_GC(vis)->version++;

	if (vis->opgc->gcchanged != NULL)
		vis->opgc->gcchanged(vis, GGI_GCCHANGED_CLIP);

	return 0;
}


int ggiGetGCClipping(ggi_visual_t vis,int *left,int *top,int *right,int *bottom)
{
	if (vis==NULL || LIBGGI_GC(vis)==NULL)
		return -1;

	*left   = LIBGGI_GC(vis)->cliptl.x;
	*top    = LIBGGI_GC(vis)->cliptl.y;
	*right  = LIBGGI_GC(vis)->clipbr.x;
	*bottom = LIBGGI_GC(vis)->clipbr.y;

	return 0;
}
