/* ------------------------------------------------------------------------ 
 *	color.c  :  Part of the MonoText target of GGI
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

#include <ggi/libggi.h>

#include "ggi-dl.h"
#include "internal.h"
#include "debug.h"

#include "monotext.h"


int GGIsetpalvec(ggi_visual *vis, int start, int len, ggi_color *colormap)
{
	MonotextHook *mt = VIS_PRIVATE(vis);

	DPRINT("display-monotext: SetPalVec(%d,%d)\n", start, len);
	
	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	if (len > 0) {
		UPDATE_MOD(mt, 0, 0, mt->size.x, mt->size.y);
	}

	for (; len > 0; len--, start++, colormap++) {

		int r = (colormap->r >> 11) & 0x1f;
		int g = (colormap->g >> 11) & 0x1f;
		int b = (colormap->b >> 11) & 0x1f;

		mt->colormap[start] = *colormap;

		mt->greymap[start] = 
			mt->rgb_to_grey[(r << 10) | (g << 5) | b];
	}
	
	return EOK;
}

int GGIgetpalvec(ggi_visual *vis, int start, int len, ggi_color *colormap)
{
	MonotextHook *mt = VIS_PRIVATE(vis);

	DPRINT("display-monotext: SetPalVec(%d,%d)\n", start, len);
	
	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	for (; len > 0; len--, start++, colormap++) {
		*colormap = mt->colormap[start];
	}

	return EOK;
}

/* Do closest-match-mapping.
 * This little fishie uses the actual distance.
 */

ggi_pixel GGImapcolor(ggi_visual *vis, ggi_color *col)
{
	MonotextHook *mt = VIS_PRIVATE(vis);

	int closest=0;
	int i;

	uint32 closedist;

	closedist = (1 << 24) * 4;
	
	for (i=0; i < 256; i++) {

		int dr = (col->r - mt->colormap[i].r) >> 4;
		int dg = (col->g - mt->colormap[i].g) >> 4;
		int db = (col->b - mt->colormap[i].b) >> 4;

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

	DPRINT("display-monotext: mapcolor %02x%02x%02x -> %02x%02x%02x.\n",
		col->r >> 8, col->g >> 8, col->b >> 8,
		mt->colormap[closest].r >> 8, mt->colormap[closest].g >> 8,
		mt->colormap[closest].b >> 8);

	return closest;
}

/* Map pixel to color
 */

int GGIunmappixel(ggi_visual *vis, ggi_uint pixel, ggi_color *col)
{
	MonotextHook *mt = VIS_PRIVATE(vis);

	if ((col == NULL) || (pixel >= 256)) {
		return -1;
	}

	*col = mt->colormap[pixel];

	return EOK;	
}
