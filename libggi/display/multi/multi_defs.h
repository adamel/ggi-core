/* ------------------------------------------------------------------------
 *	multi_defs.h
 * ------------------------------------------------------------------------
 *
 * 	Copyright (C) 1998  Andrew Apted  <andrew@ggi-project.org>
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

#ifndef _DISPLAY_MULTI_H
#define _DISPLAY_MULTI_H

#include <unistd.h>

#include "ggi-dl.h"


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
