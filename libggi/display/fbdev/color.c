/* ------------------------------------------------------------------------ 
 *	color.c  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * ------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <linux/fb.h>

#include <ggi/ggi.h>

#include "ggi-dl.h"
#include "internal.h"
#include "debug.h"

#include "fbdev.h"


void fbdev_save_palette(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	struct fb_cmap cmap;

	if ((ff->orig_var.bits_per_pixel < 1) || 
	    (ff->orig_var.bits_per_pixel > 8)) {
		return;
	}

	cmap.start  = 0;
	cmap.len    = 1 << ff->orig_var.bits_per_pixel;
	cmap.red    = ff->orig_reds;
	cmap.green  = ff->orig_greens;
	cmap.blue   = ff->orig_blues;
	cmap.transp = NULL;

	if (ioctl(ff->fb_fd, FBIOGETCMAP, &cmap) < 0) {
		DPRINT("display-fbdev: GETCMAP failed.\n");
		return;
	}

	DPRINT("display-fbdev: Saved palette (len=%d).\n", cmap.len);
}

void fbdev_restore_palette(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	struct fb_cmap cmap;

	if ((ff->orig_var.bits_per_pixel < 1) || 
	    (ff->orig_var.bits_per_pixel > 8)) {
		return;
	}

	cmap.start  = 0;
	cmap.len    = 1 << ff->orig_var.bits_per_pixel;
	cmap.red    = ff->orig_reds;
	cmap.green  = ff->orig_greens;
	cmap.blue   = ff->orig_blues;
	cmap.transp = NULL;

	if (ioctl(ff->fb_fd, FBIOPUTCMAP, &cmap) < 0) {
		DPRINT("display-fbdev: PUTCMAP failed.\n");
		return;
	}

	DPRINT("display-fbdev: Restored palette (len=%d).\n", cmap.len);
}


/* ---------------------------------------------------------------------- */


int GGIsetpalvec(ggi_visual *vis, int start, int len, ggi_color *colormap)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	struct fb_cmap cmap;


	DPRINT("display-fbdev: SetPalVec(%d,%d)\n", start, len);
	
	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	cmap.start  = start;
	cmap.len    = len;
	cmap.red    = & ff->reds[start];
	cmap.green  = & ff->greens[start];
	cmap.blue   = & ff->blues[start];
	cmap.transp = NULL;

	for (; len > 0; start++, colormap++, len--) {
	
		ff->reds[start]   = colormap->r;
		ff->greens[start] = colormap->g;
		ff->blues[start]  = colormap->b;
	}


	if (ioctl(ff->fb_fd, FBIOPUTCMAP, &cmap) < 0) {
		DPRINT("display-fbdev: PUTCMAP failed.");
		return -1;
	}

	return 0;
}


int GGIgetpalvec(ggi_visual *vis, int start, int len, ggi_color *colormap)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	DPRINT("display-fbdev: GetPalVec(%d,%d)\n", start, len);

	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	for (; len > 0; start++, colormap++, len--) {
	
		colormap->r = ff->reds[start];
		colormap->g = ff->greens[start];
		colormap->b = ff->blues[start];
	}

	return 0;
}

/* Do closest-match-mapping.
 * This uses the sum of the squares for distance checking.
 */

ggi_pixel GGImapcolor(ggi_visual *vis, ggi_color *col)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	int closest=0;
	int i;

	uint32 closedist;


	if (LIBGGI_MODE(vis)->graphtype == GT_32BIT) {  /* !!! */
	
		return ((col->r & 0xff00) << 8) |
		       ((col->g & 0xff00)     ) |
		       ((col->b & 0xff00) >> 8);
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_24BIT) {  /* !!! */
	
		return ((col->r & 0xff00) << 8) |
		       ((col->g & 0xff00)     ) |
		       ((col->b & 0xff00) >> 8);
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_16BIT) {  /* !!! */
	
		return ((col->r & 0xf800)      ) |
		       ((col->g & 0xfc00) >>  5) |
		       ((col->b & 0xf800) >> 11);
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_15BIT) {  /* !!! */
	
		return ((col->r & 0xf800) >>  1) |
		       ((col->g & 0xf800) >>  6) |
		       ((col->b & 0xf800) >> 11);
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_TEXT16) {  /* !!! */
	
		int I = col->r + col->g + col->b;

		return  ((I & 0x8000) >> 12) |
			((col->r & 0x8000) >> 13) |
			((col->g & 0x8000) >> 14) |
			((col->b & 0x8000) >> 15);
	}

	if (LIBGGI_MODE(vis)->graphtype != GT_8BIT) {
		DPRINT("display-fbdev: unknown graphtype for mapcolor.\n");
		/* return pseudo-random pixel -- better than all black! */
		return col->r + col->g + col->b;
	}


	closedist = (1 << 24) * 4;
	
	for (i=0; i < 256; i++) {

		int dr = (col->r - ff->reds[i])   >> 4;
		int dg = (col->g - ff->greens[i]) >> 4;
		int db = (col->b - ff->blues[i])  >> 4;

		int dist = (dr*dr) + (dg*dg) + (db*db);

		if (dist < closedist) {
			closest = i;
			closedist = dist;
		}

		if (closedist == 0) {
			/* direct hit */
			break;
		}
	}

	DPRINT("display-fbdev: mapcolor %02x%02x%02x -> %02x%02x%02x.\n",
		col->r >> 8, col->g >> 8, col->b >> 8,
		ff->reds[closest] >> 8, ff->greens[closest] >> 8,
		ff->blues[closest] >> 8);

	return closest;
}

/* Map pixel to color
 */

int GGIunmappixel(ggi_visual *vis, ggi_uint pixel, ggi_color *col)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	if (LIBGGI_MODE(vis)->graphtype == GT_32BIT) {  /* !!! */

		col->r = (pixel >> 8) & 0xff00;
		col->g = (pixel     ) & 0xff00;
		col->b = (pixel << 8) & 0xff00;

		return 0;
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_24BIT) {  /* !!! */
	
		col->r = (pixel >> 8) & 0xff00;
		col->g = (pixel     ) & 0xff00;
		col->b = (pixel << 8) & 0xff00;

		return 0;
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_16BIT) {  /* !!! */
	
		col->r = (pixel      ) & 0xf800;
		col->g = (pixel <<  5) & 0xfc00;
		col->b = (pixel << 11) & 0xf800;

		return 0;
	}

	if (LIBGGI_MODE(vis)->graphtype == GT_15BIT) {  /* !!! */
	
		col->r = (pixel <<  1) & 0xf800;
		col->g = (pixel <<  6) & 0xf800;
		col->b = (pixel << 11) & 0xf800;

		return 0;
	}

	if (LIBGGI_MODE(vis)->graphtype != GT_8BIT) {
		DPRINT("display-fbdev: unknown graphtype for unmappixel.\n");
		return -1;
	}

	if ((col == NULL) || (pixel >= 256)) {
		return -1;
	}

	col->r = ff->reds[pixel];
	col->g = ff->greens[pixel];
	col->b = ff->blues[pixel];

	return 0;	
}
