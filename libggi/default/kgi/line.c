/* $Id$
***************************************************************************

   LibGGI - kgicon specific overrides for fbcon
   drawline

   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]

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

#include "genkgi.h"


int GGI_genkgi_drawline(ggi_visual *vis, int x, int y, int x2, int y2)
{
	if (1) {
		struct kgi_line arg;
		arg.x = x;
		arg.y = y;
		arg.x2 = x2;
		arg.y2 = y2;
		
		if (ioctl(GENKGI_PRIV(vis)->fd, (int)ACCEL_DRAWLINE, &arg) == 0) {
			return GGI_OK;
		}
		vis->opdraw->drawline = GENKGI_PRIV(vis)->drawline;
	}
	return GENKGI_PRIV(vis)->drawline(vis, x, y, x2, y2);
}
