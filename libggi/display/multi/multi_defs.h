/* $Id$
***************************************************************************

   Display-multi: definitions

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#ifndef _DISPLAY_MULTI_H
#define _DISPLAY_MULTI_H

#include <unistd.h>

#include <ggi/internal/ggi-dl.h>


typedef struct multi_vis
{
	struct multi_vis *next;

	ggi_visual *vis;

	/* ... visual-specific info here */

} MultiVis;

typedef struct multi_hook
{
	int vis_num;

	MultiVis *vis_list;

	/* ... global info here */

} MultiHook;


#endif /* _DISPLAY_MULTI_H */
