/* 
   Generic color mapping

   Copyright (C) 1998 Andrew Apted - andrew@ggi-project.org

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

#include "ggi-dl.h"
#include "color.h"


#define DOSHIFT(val, shift)  \
	(((shift) >= 0) ? (val) << (shift) : (val) >> -(shift))


int GGIgetpalvec(ggi_visual *vis, int start, int len, ggi_color *colmap)
{
	int nocols = 256;
	
	if (vis->palette == NULL)
		return -1;

	if (GT_SCHEME(LIBGGI_GT(vis)) != GT_TRUECOLOR) {
		nocols = 1 << GT_DEPTH(LIBGGI_GT(vis));
	}

	if ((colmap == NULL) || (start < 0) || (start+len > nocols))
		return -1;

	memcpy(colmap, vis->palette+start, len*sizeof(ggi_color));

	return 0;
}


/* ---------------------------------------------------------------------- */


static ggi_pixel match_in_palette(ggi_color *pal, int pal_len, 
				  ggi_color *col)
{
	int i, closest=0;

	uint32 closest_dist;


	closest_dist = (1 << 24) * 4;
	
	for (i=0; i < pal_len; i++) {

		int dr = (col->r - pal[i].r) >> 4;
		int dg = (col->g - pal[i].g) >> 4;
		int db = (col->b - pal[i].b) >> 4;

		int dist = (dr*dr) + (dg*dg) + (db*db);

		if (dist < closest_dist) {
			closest = i;
			closest_dist = dist;
		}

		if (closest_dist == 0) {
			/* direct hit */
			break;
		}
	}

	DPRINT("generic-color: mapped %02x%02x%02x -> %02x%02x%02x.\n",
		col->r >> 8, col->g >> 8, col->b >> 8,
		pal[closest].r >> 8, pal[closest].g >> 8,
		pal[closest].b >> 8);

	return closest;
}

static ggi_pixel map_truecolor(ggi_visual *vis, ggi_color *col)
{
	color_hook *ck = (color_hook *) vis->colorpriv;

	return (DOSHIFT(col->r, ck->red_total - 16) & 
			LIBGGI_PIXFMT(vis)->red_mask)   |
	       (DOSHIFT(col->g, ck->green_total - 16) & 
			LIBGGI_PIXFMT(vis)->green_mask) |
	       (DOSHIFT(col->b, ck->blue_total - 16) & 
			LIBGGI_PIXFMT(vis)->blue_mask);
}

ggi_pixel GGImapcolor(ggi_visual *vis, ggi_color *col)
{
	int intensity;
	
	if (col == NULL)
		return -1;


	switch (GT_SCHEME(LIBGGI_GT(vis))) {

	case GT_PALETTE:

		if (vis->palette == NULL) {
			DPRINT("Error: GGImapcolor called but "
				"vis->palette==NULL\n");
			return -1;
		}

		return match_in_palette(vis->palette,
			1 << GT_DEPTH(LIBGGI_GT(vis)), col);

	case GT_TRUECOLOR:
		
		return map_truecolor(vis, col);
		return 0;

	case GT_GREYSCALE:

		/* This formula is pretty sub-optimal */
		
		intensity = col->r*82 + col->g*124 + col->b*50;

		return intensity >> (24 - GT_DEPTH(LIBGGI_GT(vis)));
	
	case GT_TEXT:
		DPRINT("generic-color: text mapcolor() not "
			"overridden !\n");
		break;
	}

	return -2;
}


/* ---------------------------------------------------------------------- */


static void unmap_truecolor(ggi_visual *vis, ggi_color *col, ggi_pixel p)
{
	color_hook *ck = (color_hook *) vis->colorpriv;

	col->r = DOSHIFT(p & LIBGGI_PIXFMT(vis)->red_mask,
			 16 - ck->red_total);
	col->g = DOSHIFT(p & LIBGGI_PIXFMT(vis)->green_mask,
			 16 - ck->green_total);
	col->b = DOSHIFT(p & LIBGGI_PIXFMT(vis)->blue_mask,
			 16 - ck->blue_total);
}

int GGIunmappixel(ggi_visual *vis, ggi_pixel pixel, ggi_color *col)
{
	int intensity;
	
	if (col == NULL)
		return -1;
	

	switch (GT_SCHEME(LIBGGI_GT(vis))) {

	case GT_PALETTE:

		if (vis->palette == NULL) {
			DPRINT("Error: GGIunmappixel called but "
				"vis->palette==NULL\n");
			return -1;
		}

		if (pixel >= (1 << GT_DEPTH(LIBGGI_GT(vis))))
			return -1;

		*col = vis->palette[pixel];
		return 0;

	case GT_TRUECOLOR:

		unmap_truecolor(vis, col, pixel);
		return 0;

	case GT_GREYSCALE:
		
		intensity = pixel << (16 - GT_DEPTH(LIBGGI_GT(vis)));

		col->r = col->g = col->b = intensity;
		return 0;
	
	case GT_TEXT:
		DPRINT("generic-color: text unmappixel() not "
			"overridden !\n");
		break;
	}

	return -1;
}
