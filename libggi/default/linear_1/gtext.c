/* 
   Character drawing for linear-1 modes

   Copyright (C) 1995 Andreas Beck    [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan   [jmcc@ggi-project.org]
   Copyright (C) 1998 Andrew Apted   [andrew@ggi-project.org]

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

#include "font/8x8"


#define BIT_REV(x)  ((((x) & 0x80) >> 7) | (((x) & 0x40) >> 5) |  \
                     (((x) & 0x20) >> 3) | (((x) & 0x10) >> 1) |  \
                     (((x) & 0x08) << 1) | (((x) & 0x04) << 3) |  \
                     (((x) & 0x02) << 5) | (((x) & 0x01) << 7))


int GGIgetcharsize(ggi_visual *vis, int *width, int *height)
{
	*width = *height = 8;
	return 0;
}

/* High Bit Left version */

int HBL_putc(ggi_visual *vis, int x, int y, unsigned char c)
{
	int h=8, stride, rev;

	uint8 *src, *dest;
	uint8 mask, mask1, mask2;
	int shift1, shift2;

	if ((x   >= LIBGGI_GC(vis)->clipbr.x)  || 
	    (y   >= LIBGGI_GC(vis)->clipbr.y)  ||
	    (x+8 <= LIBGGI_GC(vis)->cliptl.x)  || 
	    (y+8 <= LIBGGI_GC(vis)->cliptl.y)) 
		return 0;

	if (LIBGGI_GC_FGCOLOR(vis) == LIBGGI_GC_BGCOLOR(vis)) {
		/* Just a solid box when fg == bg */
		return ggiDrawBox(vis, x, y, 8, 8);
	}

	src = font + ((int) c << 3);
	rev = (LIBGGI_GC_BGCOLOR(vis) & 1);

	if (y < LIBGGI_GC(vis)->cliptl.y) {
		int diff = LIBGGI_GC(vis)->cliptl.y - y;
		h   -= diff;
		y   += diff;
		src += diff;

	} 
	if (y+h > LIBGGI_GC(vis)->clipbr.y) {
		h = LIBGGI_GC(vis)->clipbr.y - y;
	}

	stride = LIBGGI_FB_W_STRIDE(vis);
	dest = (uint8 *) LIBGGI_CURWRITE(vis) + y*stride + (x>>3);

	if ((x & 7) == 0) {

		/* aligned putc */

		mask = 0xff;

		if (x < LIBGGI_GC(vis)->cliptl.x) {
			mask1 &= 0xff >> (LIBGGI_GC(vis)->cliptl.x - x);
		}
		if (x+8 > LIBGGI_GC(vis)->clipbr.x) {
			mask1 &= 0xff << (x+8 - LIBGGI_GC(vis)->clipbr.x);
		}
		
		if ((mask == 0xff) && !rev) {

			for(; h > 0; h--, dest += stride, src++) {
				*dest = *src;
			}

		} else if ((mask == 0xff) && rev) {

			for(; h > 0; h--, dest += stride, src++) {
				*dest = ~*src;
			}

		} else if (!rev) {

			for(; h > 0; h--, dest += stride, src++) {
				*dest = (*src & mask) | (*dest & ~mask);
			}
		} else {
			for(; h > 0; h--, dest += stride, src++) {
				*dest = (~*src & mask) | (*dest & ~mask);
			}
		}

		return 0;
	}

	/* non-aligned putc */

	mask = 0xff;

	if (x < LIBGGI_GC(vis)->cliptl.x) {
		mask &= 0xff >> (LIBGGI_GC(vis)->cliptl.x - x);
	}
	if (x+8 > LIBGGI_GC(vis)->clipbr.x) {
		mask &= 0xff << (x+8 - LIBGGI_GC(vis)->clipbr.x);
	}
	
	shift1 = x & 7;  	/* right shift */
	shift2 = (7 - shift1);  /* left shift */

	mask1 = mask >> shift1;
	mask2 = mask << shift2;
	
	if (!rev) {
		for(; h > 0; h--, dest += stride, src++) {
			dest[0]=((*src>>shift1)&mask1)|(dest[0]&~mask1);
			dest[1]=((*src<<shift2)&mask2)|(dest[1]&~mask2);
		}
	} else {
		for(; h > 0; h--, dest += stride, src++) {
			dest[0]=((~*src>>shift1)&mask1)|(dest[0]&~mask1);
			dest[1]=((~*src<<shift2)&mask2)|(dest[1]&~mask2);
		}
	}

	return 0;
}


/* ---------------------------------------------------------------------- */


/* High Bit Right version */

int HBR_putc(ggi_visual *vis, int x, int y, unsigned char c)
{
	int h=8, stride, rev;

	uint8 *src, *dest;
	uint8 mask, mask1, mask2;
	int shift1, shift2;

	if ((x   >= LIBGGI_GC(vis)->clipbr.x)  || 
	    (y   >= LIBGGI_GC(vis)->clipbr.y)  ||
	    (x+8 <= LIBGGI_GC(vis)->cliptl.x)  || 
	    (y+8 <= LIBGGI_GC(vis)->cliptl.y)) 
		return 0;

	if (LIBGGI_GC_FGCOLOR(vis) == LIBGGI_GC_BGCOLOR(vis)) {
		/* Just a solid box when fg == bg */
		return ggiDrawBox(vis, x, y, 8, 8);
	}

	src = font + ((int) c << 3);
	rev = (LIBGGI_GC_BGCOLOR(vis) & 1);

	if (y < LIBGGI_GC(vis)->cliptl.y) {
		int diff = LIBGGI_GC(vis)->cliptl.y - y;
		h   -= diff;
		y   += diff;
		src += diff;

	} 
	if (y+h > LIBGGI_GC(vis)->clipbr.y) {
		h = LIBGGI_GC(vis)->clipbr.y - y;
	}

	stride = LIBGGI_FB_W_STRIDE(vis);
	dest = (uint8 *) LIBGGI_CURWRITE(vis) + y*stride + (x>>3);

	if ((x & 7) == 0) {

		/* aligned putc */

		mask = 0xff;

		if (x < LIBGGI_GC(vis)->cliptl.x) {
			mask1 &= 0xff >> (LIBGGI_GC(vis)->cliptl.x - x);
		}
		if (x+8 > LIBGGI_GC(vis)->clipbr.x) {
			mask1 &= 0xff << (x+8 - LIBGGI_GC(vis)->clipbr.x);
		}
		
		if ((mask == 0xff) && !rev) {

			for(; h > 0; h--, dest += stride, src++) {
				*dest = BIT_REV(*src);
			}

		} else if ((mask == 0xff) && rev) {

			for(; h > 0; h--, dest += stride, src++) {
				*dest = BIT_REV(~*src);
			}

		} else if (!rev) {

			uint8 mask_r = ~BIT_REV(mask);

			for(; h > 0; h--, dest += stride, src++) {
				*dest = BIT_REV(*src & mask) | (*dest & mask_r);
			}
		} else {
			uint8 mask_r = ~BIT_REV(mask);

			for(; h > 0; h--, dest += stride, src++) {
				*dest = BIT_REV(~*src & mask) | (*dest & mask_r);
			}
		}

		return 0;
	}

	/* non-aligned putc. OPTIMISE ME !!! */

	mask = 0xff;

	if (x < LIBGGI_GC(vis)->cliptl.x) {
		mask &= 0xff >> (LIBGGI_GC(vis)->cliptl.x - x);
	}
	if (x+8 > LIBGGI_GC(vis)->clipbr.x) {
		mask &= 0xff << (x+8 - LIBGGI_GC(vis)->clipbr.x);
	}
	
	shift1 = x & 7;  	/* right shift */
	shift2 = (7 - shift1);  /* left shift */

	mask1 = mask >> shift1;
	mask2 = mask << shift2;
	
	if (!rev) {
		for(; h > 0; h--, dest += stride, src++) {
			dest[0]=BIT_REV(((*src>>shift1)&mask1)|(BIT_REV(dest[0])&~mask1));
			dest[1]=BIT_REV(((*src<<shift2)&mask2)|(BIT_REV(dest[1])&~mask2));
		}
	} else {
		for(; h > 0; h--, dest += stride, src++) {
			dest[0]=BIT_REV(((~*src>>shift1)&mask1)|(BIT_REV(dest[0])&~mask1));
			dest[1]=BIT_REV(((~*src<<shift2)&mask2)|(BIT_REV(dest[1])&~mask2));
		}
	}

	return 0;
}
