/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@hp.rz.uni-duesseldorf.de
   Copyright (C) 1997 Jason McMullan - jmcc@cs.cmu.edu
   Copyright (C) 1998 Andrew Apted - andrew.apted@ggi-project.org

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

#include "ggi-dl.h"

int (*fallback_crossblit) (ggi_visual *src,int sx,int sy,int w, int h,
			   ggi_visual *dst,int dx,int dy);

/* Cross blitting of a rectangular area. Speedup for 32 bit.
 */
int GGIcrossblit(ggi_visual *src, int sx, int sy, int w, int h, 
		 ggi_visual *dst, int dx, int dy)
{
	uint32 *srcp, *dstp;

	ggi_directbuffer_t buf;
        ggi_pixellinearbuffer *plb = NULL;
        	
	/* search for a directbuffer where we can blit from faster ... */

	for (;;) {
		if ((ggiDBGetBuffer(src, &buf) != 0) || (buf==NULL)) {
			break;
		}

		/* !!! FIXME for frames */

		if ((ggiDBGetLayout(buf) == blPixelLinearBuffer) &&
		    ((plb = ggiDBGetPLB(buf)) != NULL)) {
			break;
		}
	}

	/* !!! Need to check our buffer format (dst) as well as src
	 * buffer format (in plb->setup).  The following is wrong.
	 */

	if (plb->setup != sp32a32b8g8r8A8) {
		return fallback_crossblit(src, sx, sy, w, h, dst, dx, dy);
	}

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
	
	if (!plb || sx < 0 || sy < 0 ||
	    sx+w > LIBGGI_FB_WIDTH(src) || 
	    sy+h > LIBGGI_FB_HEIGHT(src)) {

		return fallback_crossblit(src, sx, sy, w, h, dst, dx, dy);
	}

	
	srcp = (uint32 *) plb->read;
	dstp = (uint32 *) LIBGGI_FB_LINEAR(dst);

	srcp += LIBGGI_FB_WIDTH(src)*sy + sx;
	dstp += LIBGGI_FB_WIDTH(dst)*dy + dx;

	for (; h > 0; h--) {
		memcpy(dstp, srcp, w << 2);
		srcp += LIBGGI_FB_WIDTH(src);
		dstp += LIBGGI_FB_WIDTH(dst);
	}

	return 0;
}

#if 0
/* This is the old stretching code.  I haven't deleted it -- it could
 * come it handy when implementing ggiStretchBlit() in libggi2d.
 */

	{		/* STETCH */

		ggi_uint pixel;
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
