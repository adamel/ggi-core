/* 
 * Tile target for GGI.
 *
 * Copyright (C) 1998 Steve Cheng <steve@ggi-project.org>
 *
 * Tile is a target that allows you to lay a (large) display area over
 * multiple displays.  It is like those large screens on the wall that are
 * actually composed of rows of monitors each displaying a smaller part of
 * the image, but this target is probably less efficient because it's done
 * by software rather than hardware.  Howvever it is more flexible because
 * the tiles are not restricted to any grid; in fact, the "tiles" can be
 * mapped to any area of the display, and some areas can even be unmapped!
 *
 * The target requires arguments in the form of 
 * 
 * 	"offx,offy,sizex,sizey,(subdisplay):..."
 *
 * where offx and offy are the tile's offset from the main display,
 *       sizex and sizey are the size of the tile,
 *       subdisplay is the display name to open for the tile,
 *
 *   and ... is more tiles following the same format as above.
 *
 * The subdisplay name must be in parantheses.  A colon separates the
 * individual tiles. offx,offy,sizex,sizey are integers.
 *
 * For example, this makes an equal 4x4 tile display of 320x200:
 *
 *        "display-tile:0,0,320,200,(display-x),
 *                      320,0,320,200,(display-x),
 *                      0,200,320,200,(display-x),
 *                      320,200,320,200,(display-x)" (on one line)
 *
 * Finally, visible.{x/y} passed to ggiSetMode() is ignored, because
 * the physical dimensions are already specified in the arguments.
 *
 *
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

struct TileHooks {
	int numvis;
	ggi_visual_t *vislist;
	ggi_coord *vis_origins;
	ggi_coord *vis_sizes;
	void *buf;
	void (*oldsynchandler) (int);
	int isasync;
	int syncpid;
	int flushlock;
	int xoff, yoff;
};

#define SYNCFPS		20
#define SYNCSIGNAL	SIGPROF
