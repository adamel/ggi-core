/* $Id$
***************************************************************************

   Graphics library for GGI.  Arbitrary lines.

   Copyright (C) 1998 Marcus Sundberg [marcus@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>
#include "Xvisual.h"

int GGI_Xlib_drawline(ggi_visual *vis,int x1,int y1,int x2,int y2)
{
	XDrawLine(XLIB_PRIV(vis)->display, 
			  XLIB_PRIV(vis)->window,
			  XLIB_PRIV(vis)->gc,
			  x1, y1, x2, y2);

	XLIB_DOSYNC(vis);
	return 0;
}
