/* $Id$
***************************************************************************

   Display-trueemu : events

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

#include <string.h>
#include <stdlib.h>

#include <ggi/internal/ggi-dl.h>

#include "trueemu.h"


static void cycle_dither(ggi_visual *vis)
{
	TrueemuHook *th = TRUEEMU_PRIV(vis);
	
	int old_dith = th->flags & TE_DITHER_MASK;

	th->flags &= ~TE_DITHER_MASK;

	switch (old_dith)
	{
		case TRUEEMU_F_DITHER_0:
			th->flags |= TRUEEMU_F_DITHER_2;
			break;

		case TRUEEMU_F_DITHER_2:
			th->flags |= TRUEEMU_F_DITHER_4;
			break;

		default:
			th->flags |= TRUEEMU_F_DITHER_0;
			break;
	}

	_ggi_trueemu_NewMode(vis);
}

static void cycle_palette(ggi_visual *vis)
{
	TrueemuHook *th = TRUEEMU_PRIV(vis);
	
	int old_pal = th->flags & TE_PALETTE_MASK;

	th->flags &= ~TE_PALETTE_MASK;

	switch (old_pal)
	{
		case TRUEEMU_F_RGB:
			th->flags |= TRUEEMU_F_CUBE;
			break;

		case TRUEEMU_F_CUBE:
			th->flags |= TRUEEMU_F_PASTEL;
			break;

		default:
			th->flags |= TRUEEMU_F_RGB;
			break;
	}

	_ggi_trueemu_NewMode(vis);
}


#define SHIFT_MODS  ((1 << GGI_KM_SHIFT) | (1 << GGI_KM_SHIFTL) | (1 << GGI_KM_SHIFTR))
#define CTRL_MODS  ((1 << GGI_KM_CTRL) | (1 << GGI_KM_CTRLL) | (1 << GGI_KM_CTRLR))
#define ALT_MODS   ((1 << GGI_KM_ALTL) | (1 << GGI_KM_ALTR))


static int handle_special_events(ggi_visual *vis, ggi_event *ev)
{
	/* returns: 1 if swallows event, 0 otherwise */

	if (ev->any.type == evExpose) {
		_ggi_trueemu_NewMode(vis);
		return 1;
	}

	/* handle hot-keys */
	
	if ((ev->any.type == evKeyPress) &&
	    ((ev->key.effect & CTRL_MODS) != 0) &&
	    ((ev->key.effect & ALT_MODS) != 0)) {

		switch (ev->key.label) {
			
			case 'd':
				cycle_dither(vis);
				return 1;
			
			case 'p':
				cycle_palette(vis);
				return 1;
		}
	}

	return 0;
}


/* ---------------------------------------------------------------------- */


#include "../common/evqueue.inc"

ggi_event_mask GGI_trueemu_eventpoll(ggi_visual_t vis, ggi_event_mask mask,
			    struct timeval *t)
{
	TrueemuHook *th = TRUEEMU_PRIV(vis);

	ggi_event_mask evmask;


	DPRINT("display-trueemu: eventpoll mask=0x%08x ", mask);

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

		struct timeval before, after;
		

		if (t) gettimeofday(&before, NULL);

		par_mask = ggiEventPoll(th->parent, emAll, t);

		if (par_mask == 0) {
			/* parent must have timed out */
			return 0;
		}

		/* update timeout */

		if (t) {
			gettimeofday(&after, NULL);

			t->tv_sec  += (after.tv_sec  - before.tv_sec);
			t->tv_usec += (after.tv_usec - before.tv_usec);

			if (t->tv_usec < 0) {
				t->tv_sec--;
				t->tv_usec += 1000000;
			}
			if (t->tv_usec >= 1000000) {
				t->tv_sec++;
				t->tv_usec -= 1000000;
			}

			DPRINT("timeout->(%d,%d)\n", t->tv_sec, t->tv_usec);
		}
		
		/* handle event */

		ggiEventRead(th->parent, &ev, emAll);

		if (handle_special_events(vis, &ev)) {
			continue;
		}

		_ggiEvQueueAdd(vis, &ev);
	}

	return evmask;
}

int GGI_trueemu_eventread(ggi_visual_t vis, ggi_event *ev, ggi_event_mask mask)
{
	/* Block if we don't have anything queued... */
	
	GGI_trueemu_eventpoll(vis, mask, NULL);

	return _ggiEvQueueRelease(vis, ev, mask);
}
