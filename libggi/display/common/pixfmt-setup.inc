/* $Id$
***************************************************************************

   Set up vis->pixfmt for 'default' modes when the target doesn't care. 
   E.g. memory target. 

   If your target's mode deviate in any way from the 'default' then do
   NOT use this code.

   Copyright (C) 1998  Andrew Apted     [andrew.apted@ggi-project.org]
   Copyright (C) 1998  Steve Cheng      [steve@ggi-project.org]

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

/* Assumes pixfmt is zero'ed, but you could also set some
   flags and this will not overwrite it. */

static int setup_pixfmt(ggi_pixelformat *pixfmt, ggi_graphtype gt)
{

	pixfmt->depth = GT_DEPTH(gt);
	pixfmt->size  = GT_SIZE(gt);

	pixfmt->stdformat=0;
	/* FIXME ! check prerequisites right ! */
	switch(gt)
	{
		case GT_CONSTRUCT(8, GT_PALETTE, 8):
			pixfmt->stdformat=GGI_DB_STD_8a8i8;break;
		case GT_CONSTRUCT(15, GT_TRUECOLOR, 16):
			pixfmt->stdformat=GGI_DB_STD_16a16r5g5b5A1;break;
		case GT_CONSTRUCT(16, GT_TRUECOLOR, 16):
			pixfmt->stdformat=GGI_DB_STD_16a16r5g6b5;break;
		case GT_CONSTRUCT(24, GT_TRUECOLOR, 24):
			pixfmt->stdformat=GGI_DB_STD_24a8b8g8r8;break;
		case GT_CONSTRUCT(24, GT_TRUECOLOR, 32):
			pixfmt->stdformat=GGI_DB_STD_32a32b8g8r8A8;break;

	}

	switch (GT_SCHEME(gt)) {

	case GT_PALETTE:
	case GT_GREYSCALE:

		pixfmt->clut_mask = (1 << pixfmt->depth) - 1;
		return 0;

	case GT_TEXT:

		switch (pixfmt->size) {

		case 16:
			pixfmt->texture_mask = 0x00FF;
			pixfmt->fg_mask      = 0x0F00;
			pixfmt->bg_mask      = 0xF000;
			return 0;

		case 32:
			pixfmt->texture_mask = 0xFF000000;
			pixfmt->fg_mask      = 0x000000FF;
			pixfmt->bg_mask      = 0x0000FF00;
			return 0;
		}
		break;

	case GT_TRUECOLOR:

		if (pixfmt->depth >= 3) {

			int rnum = (pixfmt->depth+1) / 3;
			int gnum = (pixfmt->depth+2) / 3;
			int bnum = (pixfmt->depth)   / 3;

			pixfmt->red_mask   = ((1 << rnum)-1) << (bnum+gnum);
			pixfmt->green_mask = ((1 << gnum)-1) << (bnum);
			pixfmt->blue_mask  = ((1 << bnum)-1);

			return 0;
		}
	}


	ggiPanic("SETUP_PIXFMT: called with unsupported graphtype!"
		" (0x%08x)\n"
		"Please report this error to the target maintainer", gt);

	return -1; /* Avoid compiler warning */
}
