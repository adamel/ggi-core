/*
 * 	(c) 1997 Andreas Beck becka@sunserver1.rz.uni-duesseldorf.de
 *
 * ------------------------------------------------------------------------
 *
 *	This program is free software; you can redistribute it and/or modify
 *	it under the terms of the GNU Library General Public License as 
 *	published by the Free Software Foundation; either version 2, or 
 *	(at your option) any later version.
 * 
 *	This program is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General Public 
 *	License	along with this program; see the file COPYING.LGPL .  
 *	If not, write to the Free Software Foundation, 675 Mass Ave, 
 *	Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
 * 
*/

#ifndef _GGI_AAVISUAL_H
#define _GGI_AAVISUAL_H

#include <aalib.h>
#include "ggi-dl.h"

#define AA_PRIV(vis) ((struct AAhooks *)LIBGGI_PRIVATE(vis))

#define MANSYNC_DOFLUSH(vis) GGIflush(vis)
#define MANSYNC_ISASYNC(vis) ((AA_PRIV(vis))->isasync)

struct AAhooks { 
	aa_context *context;
	aa_palette pal;
	int lock;
	int isasync;
	int nocols;
	ggi_color *colormap;
};


#endif
