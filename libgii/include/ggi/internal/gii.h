/* $Id$
***************************************************************************

   LibGII internals
 
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]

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

#ifndef _GGI_INTERNAL_GII_H
#define _GGI_INTERNAL_GII_H

#define _BUILDING_LIBGII

#include <ggi/types.h>
#include <ggi/events.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/gii_source.h>

#define EV_TIMESTAMP(ev)  { gettimeofday(& (ev)->any.time, NULL); }

#define GII_QUEUE_SIZE      8192
#define GII_Q_THRESHOLD     (GII_QUEUE_SIZE - sizeof(gii_event) - 1)

/* The threshold the point where events wrap back to the start of the
 * buffer.  Events are stored in the buffer in whole; they do not get
 * split in half at the end of the buffer.  Instead, the event that
 * crosses the threshold will physically be the last, and the next event
 * has offset 0 in the buffer.
 *
 * Corollary: head is always <= Q_THRESHOLD.
 */

typedef struct gii_ev_queue {
	int count;	/* number of events in the buffer */
	int head;	/* offset into buf[] where next event is put */
	int tail;	/* offset into buf[] of last event */
	uint8 buf[GII_QUEUE_SIZE];
} gii_ev_queue;

typedef struct gii_ev_queue_set {
	gii_event_mask seen;
	gii_ev_queue * queues[evLast];
} gii_ev_queue_set;

typedef struct gii_dlhandle {
	struct gii_dlhandle *next;	/* For correctly closing them all */
	void   *handle;
	struct gii_input *input;	/* For access to all other funcs. */
	int     (*init)(struct gii_input *inp,const char *args);
} gii_dlhandle;

/* Internal API calls
 */

const char 		*_giiMatchConfig(const char *name,const char *ver);
void 			*_gii_malloc(size_t size);

#include <ggi/gii.h>

#endif /* _GGI_INTERNAL_GII_H */
