/* ------------------------------------------------------------------------ 
 *	color.c   /   PalEmu target of LibGGI
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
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
#include <fcntl.h>
#include <errno.h>

#include "ggi-dl.h"

#include "palemu.h"


int GGIsetpalvec(ggi_visual *vis, int start, int len, ggi_color *colormap)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	DPRINT("display-palemu: SetPalVec(%d,%d)\n", start, len);
	
	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	if (len > 0) {
		UPDATE_MOD(ph, 0, 0, LIBGGI_VIRTX(vis), LIBGGI_VIRTY(vis));
	}

	for (; len > 0; len--, start++, colormap++) {

		ph->palette[start] = *colormap;
		ph->lookup[start] = ggiMapColor(ph->parent, colormap);
	}
	
	UPDATE_SYNC;
	return 0;
}

int GGIgetpalvec(ggi_visual *vis, int start, int len, ggi_color *colormap)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	DPRINT("display-palemu: SetPalVec(%d,%d)\n", start, len);
	
	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	for (; len > 0; len--, start++, colormap++) {
		*colormap = ph->palette[start];
	}

	return 0;
}

/* Do closest-match-mapping.
 * Note we use the sum of the squares for distance checking.
 */

ggi_pixel GGImapcolor(ggi_visual *vis, ggi_color *col)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	int closest=0, i;

	uint32 closedist = (1 << 24) * 4;
	

	for (i=0; i < 256; i++) {

		int dr = (col->r - ph->palette[i].r) >> 4;
		int dg = (col->g - ph->palette[i].g) >> 4;
		int db = (col->b - ph->palette[i].b) >> 4;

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

	DPRINT("display-palemu: mapcolor %02x%02x%02x -> %02x%02x%02x.\n",
		col->r >> 8, col->g >> 8, col->b >> 8,
		ph->palette[closest].r >> 8, 
		ph->palette[closest].g >> 8,
		ph->palette[closest].b >> 8);

	return closest;
}

/* Map pixel to color
 */

int GGIunmappixel(ggi_visual *vis, ggi_uint pixel, ggi_color *col)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	if ((col == NULL) || (pixel >= 256)) {
		return -1;
	}

	*col = ph->palette[pixel];

	return 0;	
}
