/* 
   Graphics library for GGI. Colorfunctions for X.

   Copyright (C) 1997 Andreas Beck [becka@ggi-project.org]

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

#if 0 /* generic-color does this */
ggi_pixel GGImapcolor(ggi_visual *vis,ggi_color *col)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);

	if (GT_SCHEME(LIBGGI_MODE(vis)->graphtype) == GT_PALETTE) {
/* Do closest-match-mapping. I use a || x ||_1 norm here. This is faster
 * and the measure for "closest" isn't well defined for RGB anyway.
 */
		int closest=0;
		int i;
		unsigned short closedist=0xffff,dist,d;
#undef ABS		
#define ABS(a,b) ( (a>b) ? a-b : b-a )
		for (i=0;i<xhook->nocols;i++) {
			dist=ABS(col->r,vis->palette[i].r);
			if (dist >= closedist) continue;
			d   =ABS(col->g,vis->palette[i].g);
			if (d>dist) dist=d;
			if (dist >= closedist) continue;
			d   =ABS(col->b,vis->palette[i].b);
#undef ABS
			if (d>dist) dist=d;
			if (dist >= closedist) continue;
			closest=i;
			if (dist==0) break;
			closedist=dist;
		}
		DPRINT("colmap: chose %x,%x,%x (%d) for %x,%x,%x.\n",
			   vis->palette[closest].r,
			   vis->palette[closest].g,
			   vis->palette[closest].b,closest,
			   col->r,col->g,col->b
			);
		return closest;
	} else {
#define DOSHIFT(val,shift) (((shift) < 0) ? ((ggi_pixel)val) << -(shift) : ((ggi_pixel)val) >> (shift))
		return (DOSHIFT(col->r,xhook->red_shift) & LIBGGI_PIXFMT(vis)->red_mask)
			| (DOSHIFT(col->g,xhook->green_shift) & LIBGGI_PIXFMT(vis)->green_mask)
			| (DOSHIFT(col->b,xhook->blue_shift) & LIBGGI_PIXFMT(vis)->blue_mask);
#undef DOSHIFT
	}
}
#endif


#if 0 /* generic-color does this, too! */
/* Map pixel to color
 */
int GGIunmappixel(ggi_visual *vis,ggi_pixel pixel,ggi_color *col)
{
	XColor xcol;

	if (col==NULL)
		return -1;
	
	xcol.pixel = pixel;
	XQueryColor(XLIB_PRIV(vis)->display, XLIB_PRIV(vis)->cmap, &xcol);
	
	col->r = xcol.red;
	col->g = xcol.green;
	col->b = xcol.blue;

	return 0;	
}
#endif

#ifndef GGI_DGA_TARGET

/* FIXME: Could be smarter on where to allocate colors. */

int GGIsetpalvec(ggi_visual *vis,int start,int len,ggi_color *colormap)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	
	DPRINT("X setpalette.\n");

	if (start == -1)
		start = xhook->nocols - len;

	if (colormap==NULL || start+len > xhook->nocols || start < 0)
		return -1;

	memcpy(vis->palette+start,colormap,len*sizeof(ggi_color));

	if ( start     < xhook->cmap_first ) xhook->cmap_first = start;
	if ( start+len > xhook->cmap_last  ) xhook->cmap_last  = start+len;

	return 0;
}

#else /* GGI_DGA_TARGET */

int GGIsetpalvec(ggi_visual *vis, int start, int len,ggi_color *colormap) {
	int i;
	XColor xcol;
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);

	if (colormap==NULL || start+len >XLIB_PRIV(vis)->nocols)
		return -1;

	memcpy(vis->palette+start,colormap,len*sizeof(ggi_color));

	if (xhook->XLibLock++!=0)
		{xhook->XLibLock--;return -EAGAIN;}	/* FIXME use spinlocks here !*/

	for(i = start; i<start+len; i++) {
		xcol.red  =vis->palette[i].r;
		xcol.green=vis->palette[i].g;
		xcol.blue =vis->palette[i].b;
		xcol.pixel=i;
		xcol.flags= DoRed | DoGreen | DoBlue ;
		XStoreColor(xhook->display, xhook->cmap,&xcol);
		XStoreColor(xhook->display, xhook->cmap2,&xcol);
	}

	/* Work around a nasty DGA bug */
	if (xhook->activecmap)
		XF86DGAInstallColormap(xhook->display,
				       xhook->screen, xhook->cmap);
	else
		XF86DGAInstallColormap(xhook->display,
				       xhook->screen, xhook->cmap2);

	xhook->activecmap = !xhook->activecmap;

	xhook->XLibLock--;	/* FIXME Spinlocks ... */

	return 0;
}

#endif
