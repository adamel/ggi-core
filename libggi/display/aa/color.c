/* 
   Graphics library for GGI. 
   Palette driver for X.

   Copyright (C) 1997 Andreas Beck - becka@uni-duesseldorf.de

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

#include <math.h>
#include <sys/ioctl.h>

#include "ggi-dl.h"
#include "debug.h"
#include "aavisual.h"
#include <ggi/ggi_commands.h>

/* Do closest-match-mapping. I use a || x ||_1 norm here. This is faster
 * and the measure for "closest" istn't well defined for RGB anyway.
 */
ggi_pixel GGImapcolor(ggi_visual *vis,ggi_color *col)
{
	int closest=0;
	int i;
	unsigned short closedist=0xffff,dist,d;
	
#undef ABS
#define ABS(a,b) ( (a>b) ? a-b : b-a )
		for (i=0;i<AA_PRIV(vis)->nocols;i++) {
			dist=ABS(col->r,AA_PRIV(vis)->colormap[i].r);
			if (dist >= closedist) continue;
			d   =ABS(col->g,AA_PRIV(vis)->colormap[i].g);
			if (d>dist) dist=d;
			if (dist >= closedist) continue;
			d   =ABS(col->b,AA_PRIV(vis)->colormap[i].b);
#undef ABS
			if (d>dist) dist=d;
			if (dist >= closedist) continue;
			closest=i;
			if (dist==0) break;
			closedist=dist;
		}
		DPRINT("colmap: chose %x,%x,%x (%d) for %x,%x,%x.\n",
			AA_PRIV(vis)->colormap[closest].r,
			AA_PRIV(vis)->colormap[closest].g,
			AA_PRIV(vis)->colormap[closest].b,closest,
			col->r,col->g,col->b
			);
		return closest;
}

/* Map pixel to color
 */
int GGIunmappixel(ggi_visual *vis,ggi_uint pixel,ggi_color *col)
{
	if (col==NULL || pixel>=AA_PRIV(vis)->nocols)
		return -1;

	*col=AA_PRIV(vis)->colormap[pixel];

	return EOK;	
}

int GGIsetpalvec(ggi_visual *vis,int start,int len,ggi_color *colormap)
{
	int x;
        struct AAhooks *AAhook=VIS_PRIVATE(vis);
                                                                                        	
	DPRINT("X setpalette.\n");
	if (colormap==NULL || start+len >AA_PRIV(vis)->nocols)
		return -1;

	memcpy(AA_PRIV(vis)->colormap+start,colormap,len*sizeof(ggi_color));

       	for(x=start;x<start+len;x++)
	{
		aa_setpalette(AAhook->pal, x, AA_PRIV(vis)->colormap[x].r>>8,
       				 AA_PRIV(vis)->colormap[x].g>>8, AA_PRIV(vis)->colormap[x].b>>8 );
	}

	return 0;
}

int GGIgetpalvec(ggi_visual *vis,int start,int len,ggi_color *colormap)
{
	if (colormap==NULL || start+len >AA_PRIV(vis)->nocols)
		return -1;

	memcpy(colormap,AA_PRIV(vis)->colormap+start,len*sizeof(ggi_color));

	return 0;
}
  
