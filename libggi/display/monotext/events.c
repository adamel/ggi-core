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

#include <string.h>
#include <stdlib.h>

#include "ggi-dl.h"

#include "monotext.h"


#define SHIFT_MODS  ((1 << GGI_KM_SHIFT) | (1 << GGI_KM_SHIFTL) | (1 << GGI_KM_SHIFTR))
#define CTRL_MODS  ((1 << GGI_KM_CTRL) | (1 << GGI_KM_CTRLL) | (1 << GGI_KM_CTRLR))
#define ALT_MODS   ((1 << GGI_KM_ALT) | (1 << GGI_KM_ALTGR))


static void cycle_accuracy(ggi_visual *vis)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);
	
	/* ... */

	/* monotextNewMode(vis); */
}


static int handle_special_events(ggi_visual *vis, ggi_event *ev)
{
	/* returns: 1 if swallows event, 0 otherwise */

	if (ev->any.type == evExpose) {

		monotextUpdate(vis, 0, 0, 
				LIBGGI_MODE(vis)->virt.x,
				LIBGGI_MODE(vis)->virt.y);
		return 1;
	}

	/* handle hot-keys */
	
	if ((ev->any.type == evKeyPress) &&
	    ((ev->key.effect & CTRL_MODS) != 0) &&
	    ((ev->key.effect & ALT_MODS) != 0)) {

		switch (ev->key.label) {
			case 'a':
				cycle_accuracy(vis);
				return 1;
		}
	}

	return 0;
}


/* ---------------------------------------------------------------------- */


#include "../common/evqueue.inc"

ggi_event_mask GGIeventpoll(ggi_visual_t vis, ggi_event_mask mask,
			    struct timeval *t)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);

	ggi_event_mask evmask;


	DPRINT("display-monotext: eventpoll mask=0x%08x ", mask);

	if (t == NULL) {
		DPRINT("timeout=NULL\n");
	} else {
		DPRINT("timeout=(%d,%d)\n", t->tv_sec, t->tv_usec);
	}


	for (evmask = _ggiEvQueueSeen(vis, mask);
	     evmask == 0;
	     evmask = _ggiEvQueueSeen(vis, mask)) {

		ggi_event ev;

		ggi_event_mask par_mask;


		/* !!!! FIXME: doesn't decrement timeout */

		par_mask = ggiEventPoll(mt->parent, emAll, t);

		if (par_mask == 0) {
			/* parent must have timed out */
			return 0;
		}

		ggiEventRead(mt->parent, &ev, emAll);

		if (handle_special_events(vis, &ev)) {
			continue;
		}

		_ggiEvQueueAdd(vis, &ev);
	}

	return evmask;
}

int GGIeventread(ggi_visual_t vis, ggi_event *ev, ggi_event_mask mask)
{
	/* Block if we don't have anything queued... */
	
	GGIeventpoll(vis, mask, NULL);

	return _ggiEvQueueRelease(vis, ev, mask);
}
