/* 
 *  rectangle drawing
 *
 *  Copyright (C) 1998 Thomas Tanner. See CREDITS for details.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 */

#include "lib.h"
#include "util.h"

/*----------------------------------------------------------------------*/

void	GGINAME(fillRect_SET)(ggi_visual_t vis, int x1, int y1, int x2, int y2)
{
	int	width, height;
	uchar	*ptr, color;
	
	CLIPRECT(vis,x1,y1,x2,y2,height);
	color = GGI2D_GC_FILLCOL(vis);
	height = y2 - y1 + 1; 
	ptr = LFBADDR(vis,x1,y1);
	if (x1 == 0 && x2 == GGI_FB_WIDTH(vis)-1) 
		memset(ptr, color, GGI_FB_BPL(vis)*height);
	else {
		width = x2 - x1 + 1;
		while (height--) { 
			memset(ptr, color, width); 
			ptr += GGI_FB_BPL(vis); 
		}
	}
}

/*----------------------------------------------------------------------*/
