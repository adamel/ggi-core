/* 
 * Tile target for GGI.
 *
 * Copyright (C) 1998 Steve Cheng <steve@ggi-project.org>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Library General Public License as 
 * published by the Free Software Foundation; either version 2, or 
 * (at your option) any later version.
 * 
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Library General Public License for more details.
 * 
 * You should have received a copy of the GNU Library General Public 
 * License along with this program; see the file COPYING.LGPL .  
 * If not, write to the Free Software Foundation, 675 Mass Ave, 
 * Cambridge, MA 02139, USA.
 *
 */ 

#include "ggi-dl.h"

#define MAX_VISUALS 256		/* This is an outrage! */

struct TileHooks {
	int use_db;			/* Emulate DirectBuffer ? */

	int numvis;
	ggi_visual_t vislist[MAX_VISUALS];
	ggi_coord vis_origins[MAX_VISUALS];	/* Start of tile.  Also clip area topleft. */
	ggi_coord vis_clipbr[MAX_VISUALS];	/* Clip area bottom right. */
	ggi_coord vis_sizes[MAX_VISUALS];	/* Dimensions of tile. */

	void *buf;			/* Blitting buffer */

	int isasync;
	int flushlock;

	int xoff, yoff;			/* Set origin when emulating DB */
};

#define SYNCFPS		20
#define SYNCSIGNAL	SIGPROF

#define TILE_PRIV(vis)	((struct TileHooks *)LIBGGI_PRIVATE(vis))

#define MANSYNC_DOFLUSH(vis) GGIflush_db(vis)
#define MANSYNC_ISASYNC(vis) (TILE_PRIV(vis)->isasync)

int GGIflush_db(ggi_visual *vis);       /* Prototype */
