/* $Id$
******************************************************************************

   Copyright (C) 2007 Eric Faurot	[eric.faurot@gmail.com]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <string.h>

#include <ggi/errors.h>
#include <ggi/gg-queue.h>
#include <ggi/internal/gii-evqueue.h>


struct _queued_event {
	GG_TAILQ_ENTRY(_queued_event) l;
	gii_event ev;
};

struct gii_evqueue {
	GG_TAILQ_HEAD(, _queued_event) events;
	int count[evLast];
	gii_event_mask seen;
};

/*
 * A global event pool to save some alloc/dealloc when queueing events.
 * A few notes:
 * - this needs to be cleaned when libgii is exited.
 * - we could limit the size of this pool.
 * - we could have different kind of _queued_events with different gii_event sizes
 *   to keep the memusage low. We don't expect to see many big events.
 */
static GG_TAILQ_HEAD(, _queued_event) *evpool = NULL;

static inline struct _queued_event *
event_new(void)
{
	struct _queued_event *e;
	
	if(evpool == NULL) {
		evpool = calloc(1, sizeof(*evpool));
		if(evpool == NULL)
			return NULL;
		GG_TAILQ_INIT(evpool);
	}
	
	e = GG_TAILQ_FIRST(evpool);
	if(e)
		GG_TAILQ_REMOVE(evpool, e, l);
	else
		e = calloc(1, sizeof(*e));
	return e;
}

static void
event_del(struct _queued_event *ev)
{
	GG_TAILQ_INSERT_TAIL(evpool, ev, l);
}


struct gii_evqueue *
_giiEvQueueNew(void)
{
	struct gii_evqueue *q;
	
	q = calloc(1, sizeof(*q));
	
	if(q == NULL)
		return NULL;
	
	GG_TAILQ_INIT(&q->events);
	
	return q;
}

void
_giiEvQueueDel(struct gii_evqueue *q)
{
	struct _queued_event *e;

	while((e = GG_TAILQ_FIRST(&q->events))) {
		GG_TAILQ_REMOVE(&q->events, e, l);
		event_del(e);
	}
	
	free(q);
}

int
_giiEvQueuePush(struct gii_evqueue *q, gii_event *ev)
{
	struct _queued_event *e;
	
	e = event_new();
	if(e == NULL)
		return GGI_ENOMEM;
	
	e->ev = *ev;
	GG_TAILQ_INSERT_TAIL(&q->events, e, l);
	if(q->count[ev->any.type]++ == 0)
		q->seen |=  1 << ev->any.type;
	
	return GGI_OK;
}


int
_giiEvQueuePickFirst(struct gii_evqueue *q, gii_event *ev, gii_event_mask m)
{
	struct _queued_event *e;
	
	if (m & q->seen)
		GG_TAILQ_FOREACH(e, &q->events, l)
			if ((1 << e->ev.any.type) & m) {
				GG_TAILQ_REMOVE(&q->events, e, l);
				memmove(ev, &e->ev, e->ev.any.size);
				if( --q->count[ev->any.type] == 0)
					q->seen &=  ~(1 << ev->any.type);
				event_del(e);
				
				return GGI_OK;
			}
		
	return GGI_ENOMATCH;
}

int
_giiEvQueueCount(struct gii_evqueue *q, gii_event_mask m)
{
	int n, i;

	for(n=0, i=0; i < evLast; i++) {
		if (m & (1 << i))
			n += q->count[i];
	}

	return n;
}

gii_event_mask
_giiEvQueueMask(struct gii_evqueue *q, gii_event_mask m)
{
	return m & q->seen;
}


int
_giiEvQueueDrop(struct gii_evqueue *q, gii_event_mask m)
{
	struct _queued_event *e, *n;
	int dropped;
	
	dropped = 0;
	if (m & q->seen) {
		e = GG_TAILQ_FIRST(&q->events);
		do {
			n = GG_TAILQ_NEXT(e, l);
			if ((1 << e->ev.any.type) & m) {
				GG_TAILQ_REMOVE(&q->events, e, l);
				if( --q->count[e->ev.any.type] == 0)
					q->seen &=  ~(1 << e->ev.any.type);
				event_del(e);
				dropped++;
			}
			e = n;
		} while(n && m & q->seen);
	}
	
	return dropped;
}
