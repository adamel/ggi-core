/* $Id$
***************************************************************************

   LibGGI - kgicon specific overrides for fbcon
   drawbox, fillscreen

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


int GGI_genkgi_drawbox(ggi_visual *vis, int x, int y, int w, int h)
{
	if (1) {
		struct kgi_box arg;
		arg.x = x;
		arg.y = y;
		arg.w = w;
		arg.h = h;
		
		if (ioctl(GENKGI_PRIV(vis)->fd, (int)ACCEL_DRAWBOX, &arg)
		    == 0) {
			return GGI_OK;
		}
		vis->opdraw->drawbox = GENKGI_PRIV(vis)->drawbox;
	}
	return GENKGI_PRIV(vis)->drawbox(vis, x, y, w, h);
}

int GGI_genkgi_fillscreen(ggi_visual *vis)
{
	if (ioctl(GENKGI_PRIV(vis)->fd, (int)ACCEL_FILLSCREEN, NULL) != 0) { 
		vis->opdraw->fillscreen = GENKGI_PRIV(vis)->fillscreen;
		return vis->opdraw->fillscreen(vis);
	}
	return GGI_OK;
}
