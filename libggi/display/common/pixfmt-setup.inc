/* 
   Set up vis->pixfmt for 'default' modes when the target doesn't care. 
   E.g. memory target. 

   If your target's mode deviate in any way from the 'default' then do
   NOT use this code.

   Copyright (C) 1998 Steve Cheng <steve@ggi-project.org>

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

/* Assumes pixfmt is zero'ed, but you could also set some
   flags and this will not overwrite it. */

#define PIXFMT_SETUP(pixfmt, graphtype)				\
{								\
	pixfmt->depth = GT_DEPTH(graphtype);			\
        pixfmt->size = GT_SIZE(graphtype);			\
								\
	switch(graphtype) {					\
		case GT_1BIT:					\
			pixfmt->clut_mask = 0x1;		\
			break;					\
		case GT_4BIT:					\
			pixfmt->clut_mask = 0x3;		\
			break;					\
		case GT_8BIT:					\
			pixfmt->clut_mask = 0xFF;		\
			break;					\
		/* 5:5:5 */					\
		case GT_15BIT:					\
			pixfmt->red_mask = 0x7C00;		\
			pixfmt->green_mask = 0x03E0;		\
			pixfmt->blue_mask = 0x001f;		\
			break;					\
		/* 5:6:5 */					\
		case GT_16BIT:					\
			pixfmt->red_mask = 0xF800;		\
			pixfmt->green_mask = 0x07E0;		\
			pixfmt->blue_mask = 0x001F;		\
			break;					\
		/* 8:8:8 */					\
		case GT_24BIT:					\
		case GT_32BIT:					\
			pixfmt->red_mask = 0xFF0000;		\
			pixfmt->green_mask = 0xFF00;		\
			pixfmt->blue_mask = 0xFF;		\
			break;					\
		case GT_TEXT16:					\
			pixfmt->texture_mask = 0xFF;		\
			pixfmt->fg_mask = 0x0F00;		\
			pixfmt->bg_mask = 0xF000;		\
			break;					\
		case GT_TEXT32:					\
			pixfmt->texture_mask = 0xFFFF;		\
			pixfmt->fg_mask = 0xFF0000;		\
			pixfmt->bg_mask = 0xFF000000;		\
			break;					\
		default:					\
			fprintf(stderr, "SETUP_PIXFMT: unsupported graphtype!\n");	\
			pixfmt->depth = pixfmt->size = 0;	\
	}							\
}

