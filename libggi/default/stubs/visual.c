/* $Id$
***************************************************************************

   Generic drawing library

   Copyright (C) 1995 Andreas Beck     [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan   [jmcc@ggi-project.org]
   Copyright (C) 1998 Andrew Apted     [andrew@ggi-project.org]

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

***************************************************************************
*/

#include <ggi/internal/ggi-dl.h>

extern int L1_puthline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L2_puthline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L3_puthline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L4_puthline(ggi_visual *vis, int x, int y, int w, void *buffer);

extern int L1_putvline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L2_putvline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L3_putvline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L4_putvline(ggi_visual *vis, int x, int y, int w, void *buffer);

extern int L1_gethline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L2_gethline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L3_gethline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L4_gethline(ggi_visual *vis, int x, int y, int w, void *buffer);

extern int L1_getvline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L2_getvline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L3_getvline(ggi_visual *vis, int x, int y, int w, void *buffer);
extern int L4_getvline(ggi_visual *vis, int x, int y, int w, void *buffer);

int GGIdlinit(ggi_visual *vis, const char *version)
{
	/* Generic drawing
	 */
	vis->opdraw->putc=GGIputc;
	vis->opdraw->puts=GGIputs;
	vis->opdraw->getcharsize=GGIgetcharsize;

	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->drawpixel_nc=GGIdrawpixel_nc;
	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->drawhline_nc=GGIdrawhline_nc;
	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->drawvline_nc=GGIdrawvline_nc;
	vis->opdraw->drawbox=GGIdrawbox;
	vis->opdraw->drawline=GGIdrawline;
	
	if (! (GT_SUBSCHEME(LIBGGI_GT(vis)) & GT_SUB_PACKED_GETPUT))

	switch ((GT_SIZE(LIBGGI_GT(vis)) + 7) / 8) {

		case 1: vis->opdraw->puthline=L1_puthline;
			vis->opdraw->putvline=L1_putvline;
			vis->opdraw->gethline=L1_gethline;
			vis->opdraw->getvline=L1_getvline;
			break;

		case 2: vis->opdraw->puthline=L2_puthline;
			vis->opdraw->putvline=L2_putvline;
			vis->opdraw->gethline=L2_gethline;
			vis->opdraw->getvline=L2_getvline;
			break;

		case 3: vis->opdraw->puthline=L3_puthline;
			vis->opdraw->putvline=L3_putvline;
			vis->opdraw->gethline=L3_gethline;
			vis->opdraw->getvline=L3_getvline;
			break;

		case 4: vis->opdraw->puthline=L4_puthline;
			vis->opdraw->putvline=L4_putvline;
			vis->opdraw->gethline=L4_gethline;
			vis->opdraw->getvline=L4_getvline;
			break;
	}

	vis->opdraw->putbox=GGIputbox;
	vis->opdraw->getbox=GGIgetbox;

	vis->opdraw->copybox=GGIcopybox;
	vis->opdraw->crossblit=GGIcrossblit;
	vis->opdraw->fillscreen=GGIfillscreen;

	return GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return 0;
}
		
#include <ggi/internal/ggidlinit.h>
