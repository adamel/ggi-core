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
	
	if (start == GGI_PALETTE_DONTCARE) {
		start = 0;
	}

	if ((start < 0) || (len < 0) || (start+len > 256)) {
		return -1;
	}

	memcpy(vis->palette+start, colormap, len*sizeof(ggi_color));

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
