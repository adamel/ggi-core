/* ------------------------------------------------------------------------
 *	events.c  - part of the MonoText target of GGI.
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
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

#include "monotext.h"


#define SHIFT_MODS  ((1 << GGI_KM_SHIFT) | (1 << GGI_KM_SHIFTL) | (1 << GGI_KM_SHIFTR))
#define CTRL_MODS  ((1 << GGI_KM_CTRL) | (1 << GGI_KM_CTRLL) | (1 << GGI_KM_CTRLR))
#define ALT_MODS   ((1 << GGI_KM_ALT) | (1 << GGI_KM_ALTGR))


static void cycle_accuracy(ggi_visual *vis)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);

	/* ... */
}

ggi_event_mask GGIeventpoll(ggi_visual *vis, ggi_event_mask mask,
			    struct timeval *tv)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);
	
	return ggiEventPoll(mt->parent, mask, tv);
}

int GGIeventread(ggi_visual *vis, ggi_event *ev, ggi_event_mask mask)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);

	int num;

	for (;;) {
		num = ggiEventRead(mt->parent, ev, mask);
		
		if (num < 0) {
			return num;
		}

		/* handle hot-keys */
		
		if ((ev->any.type != evKeyPress) ||
		    ((ev->key.effect & CTRL_MODS) == 0) ||
		    ((ev->key.effect & ALT_MODS) == 0)) {

			return num;
		}
		
		switch (ev->key.label) {
			
			case 'a':
				cycle_accuracy(vis);
				break;
			
			default:
				/* unknown hot-key */
				return num;
		}
	}
}
