/* $Id$
***************************************************************************

   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck     [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan   [jmcc@ggi-project.org]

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

#include "stublib.h"

/*************************************/
/* fill (erase) the (virtual) screen */
/*************************************/

int GGI_stubs_fillscreen(ggi_visual *vis)
{
	/* Clipping is simple here */
	return ggiDrawBox(vis,
		LIBGGI_GC(vis)->cliptl.x,
		LIBGGI_GC(vis)->cliptl.y,
		LIBGGI_GC(vis)->clipbr.x-LIBGGI_GC(vis)->cliptl.x,
		LIBGGI_GC(vis)->clipbr.y-LIBGGI_GC(vis)->cliptl.y);
}

