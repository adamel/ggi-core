/* ------------------------------------------------------------------------
 *	events.c  - part of the MonoText target of GGI.
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	This library is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this library; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
 */

#include "ggi-dl.h"
#include "debug.h"

#include "monotext.h"


ggi_event_mask GGIeventpoll(ggi_visual *vis, ggi_event_mask mask,
			    struct timeval *tv)
{
	MonotextHook *th = LIBGGI_PRIVATE(vis);
	
	return ggiEventPoll(th->parent, mask, tv);
}

int GGIeventread(ggi_visual *vis, ggi_event *ev, ggi_event_mask mask)
{
	MonotextHook *th = LIBGGI_PRIVATE(vis);

	int err;

	for (;;) {
		err = ggiEventRead(th->parent, ev, mask);
		
		if (err < 0) {
			return err;
		}

		/* handle any hotkeys here ... */
		
		return err;
	}
}
