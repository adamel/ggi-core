/* $Id$
***************************************************************************

   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan [jmcc@ggi-project.org]
   Copyright (C) 1998 Andrew Apted [andrew.apted@ggi-project.org]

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

int (*fallback_crossblit) (ggi_visual *src,int sx,int sy,int w, int h,
			   ggi_visual *dst,int dx,int dy);

/* Cross blitting of a rectangular area. Speedup for 32 bit.
 */
int GGIcrossblit(ggi_visual *src, int sx, int sy, int w, int h, 
		 ggi_visual *dst, int dx, int dy)
{
	/* clipping */

	if (dx < LIBGGI_GC(dst)->cliptl.x) {
		int diff = LIBGGI_GC(dst)->cliptl.x - dx;
		sx += diff;
		dx += diff;
		w  -= diff;
	}
	if (dy < LIBGGI_GC(dst)->cliptl.y) {
		int diff = LIBGGI_GC(dst)->cliptl.y - dy;
		sy += diff;
		dy += diff;
		h  -= diff;
	}
	if (dx+w > LIBGGI_GC(dst)->clipbr.x) {
		w = LIBGGI_GC(dst)->clipbr.x - dx;
	}
	if (dy+h > LIBGGI_GC(dst)->clipbr.y) {
		h = LIBGGI_GC(dst)->clipbr.y - dy;
	}
	
	if ((w <= 0) || (h <= 0)) {
		return 0;
	}
	
	if (sx < 0 || sy < 0 ||
	    sx+w > LIBGGI_VIRTX(src) || 
	    sy+h > LIBGGI_VIRTY(src)) {

		return fallback_crossblit(src, sx, sy, w, h, dst, dx, dy);
	}

	/* Check if the src-read and dst-write buffers are in the same format.
	 * This is a bit simplistic, but the most common case.
	 */

	if (src->r_frame->layout==dst->w_frame->layout &&	/* We _know_ dest layout is plb ...*/
	    src->r_frame->buffer.plb.pixelformat->stdformat ==	/* Same standard format ? */
	    dst->w_frame->buffer.plb.pixelformat->stdformat &&
	    dst->w_frame->buffer.plb.pixelformat->stdformat != 0	/* Not WEIRD ? */
	)
	{
		char *srcp, *dstp;
		DPRINT_LIBS("linear-32: DB-accelerating crossblit.\n");
		srcp = (char *) LIBGGI_CURREAD (src);
		dstp = (char *) LIBGGI_CURWRITE(dst);

		srcp += LIBGGI_FB_R_STRIDE(src)*sy + (sx<<2);
		dstp += LIBGGI_FB_W_STRIDE(dst)*dy + (dx<<2);

		for (; h > 0; h--) {
			memcpy(dstp, srcp, w << 2);
			srcp += LIBGGI_FB_R_STRIDE(src);
			dstp += LIBGGI_FB_W_STRIDE(dst);
		}
		return 0;
	}

	return fallback_crossblit(src, sx, sy, w, h, dst, dx, dy);
}

#if 0
/* This is the old stretching code.  I haven't deleted it -- it could
 * come it handy when implementing ggiStretchBlit() in libggi2d.
 */

	{		/* STETCH */

		ggi_pixel pixel;
		int errx,erry,ddx,ssx,ty,tx,dtx,dty;
	
		ddx=dx;ssx=sx;erry=(dh-sh)>>1;
		ty =sy+sh;tx =sx+sw;
		dty=dy+dh;dtx=dx+dw;
	
		/* The basic stretching core. Please speed me up. Teunis ? */
		for(;sy<ty;sy++,srcp+=LIBGGI_FB_WIDTH(src)*sizeof(uint32)) {
			erry+=dh;
			if (erry<=0) continue;

			while(erry>0) {
				dx=ddx;sx=ssx;errx=0;
				for(;sx<tx;sx++) {
					errx+=dw;
					if (errx<=0) continue;
					pixel=*((uint32 *)srcp+sx);

					while(errx>0 && dx<dtx) {
						*((uint32 *)dstp+dx++)=pixel;
						errx-=sw;
					}
				}
				dy++;erry-=sh;dstp+=plb->stride;
				if (dy>=dty) break;
			}
		}

	}		/* STETCH */
#endif
