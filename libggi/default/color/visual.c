/* 
   Generic color handling library

   Copyright (C) 1995 Andreas Beck - becka@ggi-project.org
   Copyright (C) 1997 Jason McMullan - jmcc@ggi-project.org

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

#include <stdlib.h>

#include "ggi-dl.h"
#include "color.h"


static int _GGIcalctotal(ggi_pixel mask)
{
	int total;

fprintf(stderr, "MASK 0x%04x = ", mask);
	for (total=0; mask != 0; mask >>= 1, total++) {
	}
fprintf(stderr, "TOTAL %d.\n", total);
	return total;
}

static void do_setup_color_info(ggi_visual *vis)
{
	color_hook *hk = (color_hook *) vis->colorpriv;
	
	if (GT_SCHEME(LIBGGI_GT(vis)) != GT_TRUECOLOR)
		return;

	hk->red_total   = _GGIcalctotal(LIBGGI_PIXFMT(vis)->red_mask);
	hk->green_total = _GGIcalctotal(LIBGGI_PIXFMT(vis)->green_mask);
	hk->blue_total  = _GGIcalctotal(LIBGGI_PIXFMT(vis)->blue_mask);
}

int GGIdlinit(ggi_visual *vis, const char *version)
{
	vis->colorpriv = _ggi_malloc(sizeof(color_hook));

	do_setup_color_info(vis);
	
	/* Color mapping
	 */
	vis->opcolor->mapcolor=GGImapcolor;
	vis->opcolor->unmappixel=GGIunmappixel;
	vis->opcolor->packcolors=GGIpackcolors;
	vis->opcolor->unpackpixels=GGIunpackpixels;

	/* Palette handling
	 */
	vis->opcolor->getpalvec=GGIgetpalvec;

	/* Gamma mapping 
	 */
	
	vis->opcolor->getgamma=GGIgetgamma;	
	vis->opcolor->setgamma=GGIsetgamma;	
	vis->opcolor->getgammamap=GGIgetgammamap;
	vis->opcolor->setgammamap=GGIsetgammamap;

	return GGI_DL_OPCOLOR;
}

int GGIdlcleanup(ggi_visual *vis)
{
	free(vis->colorpriv);

	return 0;
}
		
#include "ggidlinit.h"
