/* $Id$
******************************************************************************

   Graphics library for GGI. General Input Interface.

   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1998 Jim Ursetto	[jim.ursetto@ggi-project.org]
   Copyright (C) 1998 Andrew Apted	[andrew.apted@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#include <ggi/internal/gii.h>

#ifdef HAVE_SIGNAL_H
#include <signal.h>
#endif


#define GII_VERSIONCODE		0x00000001
#define GII_COMPATIBLE_MASK	0xffffff00


/* Static variables */
static uint32	_gii_origin_count = GII_MAXSUBLIBS;


/*
******************************************************************************
 Internal standard handlers
******************************************************************************
*/

static int _GIIstdseteventmask(struct gii_input *inp, gii_event_mask evm)
{
	inp->curreventmask=( evm & inp->targetcan );
	return 0;
}

static gii_event_mask _GIIstdgeteventmask(struct gii_input *inp)
{
	return inp->curreventmask;
}

static int _GIIstdgetselectfd(struct gii_input *inp, fd_set *readfds)
{
	memcpy(readfds, &inp->fdset, sizeof(fd_set));
	return inp->maxfd;
}


/*
******************************************************************************
 EvQueue mechanisms
******************************************************************************
*/

/* Allocate an event queue
 */
static gii_ev_queue *
_giiEvQueueSetup(void)
{
	gii_ev_queue *qp;
	
	GIIDPRINT_EVENTS("_giiEvQueueSetup() called\n");
	qp = malloc(sizeof(gii_ev_queue));
	if (qp == NULL) return NULL;
	memset(qp, 0, sizeof(gii_ev_queue));

	GIIDPRINT_EVENTS("_giiEvQueueSetup alloced %p\n", qp);
	
	return qp;
}

/* Destroy the queue for that input. Set pointer to NULL to catch late calls.
 */
static void _giiEvQueueDestroy(gii_input *inp)
{
	int queue;

	GIIDPRINT_EVENTS("_giiEvQueueDestroy(%p) called\n", inp);
	
	if (inp->queue) {
		GIIDPRINT_EVENTS("Desttroying %p, %p\n",
				 inp->queue, inp->queue->queues);
		for (queue=0; queue < evLast; queue++) {
			GIIDPRINT_EVENTS("_giiEvQueueDestroy going %d, %p\n",
					 queue, inp->queue->queues[queue]);
			if (inp->queue->queues[queue]) {
				free(inp->queue->queues[queue]);
			}
		}
		free(inp->queue);
		inp->queue = NULL;	/* Assure segfault ... */
	}
	if (inp->safequeue) {
		free(inp->safequeue);
		inp->safequeue = NULL;
	}

	GIIDPRINT_EVENTS("_giiEvQueueDestroy done\n");
}

/* Allocate the queue for that input. Individual queues are created on demand.
 */
static int _giiEvQueueAllocate(gii_input *inp)
{
	GIIDPRINT_EVENTS("_giiEvQueueAllocate(%p) called\n", inp);

	inp->queue = (gii_ev_queue_set *) malloc(sizeof(gii_ev_queue_set));
	if (inp->queue == NULL)	return GGI_ENOMEM;

	/* O.K. - initialize it */
	memset(inp->queue, 0, sizeof(gii_ev_queue_set));

	GIIDPRINT_EVENTS("Got queue_set: %p\n", inp->queue);

	return 0;
}


/* Add event to a queue
 */
static inline int 
_giiAddEvent(gii_ev_queue *qp, gii_event *ev)
{
	if (qp->head < qp->tail) {
		if ((qp->tail - qp->head - 1) < ev->size) {
			return GGI_EEVOVERFLOW;
		}	
	} else if (qp->head > qp->tail) {
		if ((qp->head + ev->size) > GII_Q_THRESHOLD) {
			/* Event crosses threshold, thus we need space
			   at start of buffer to put head (tail may be
			   at 0, but head == tail means an empty buffer).
			*/
			if (qp->tail == 0) {
				return GGI_EEVOVERFLOW;
			}
		}
	}

	/* Add the event, and mark that we've seen it.. */
	memcpy(qp->buf + qp->head, ev, ev->size);
	
	qp->count++;
	qp->head += ev->size;

	if (qp->head > GII_Q_THRESHOLD) {
		qp->head = 0;
	}

	return 0;
}


/* Peek at event at tail of queue
 */
static inline gii_event *
_giiPeekEvent(gii_ev_queue *qp)
{
	return (gii_event*) (qp->buf + qp->tail);
}


/* Delete event at tail of queue
 */
static inline void
_giiDeleteEvent(gii_ev_queue *qp)
{
	qp->count--;
	qp->tail += qp->buf[qp->tail];

	if (qp->tail > GII_Q_THRESHOLD) {
		qp->tail = 0;
	}
}	


/* Get event at tail of queue
 */
static inline void
_giiGetEvent(gii_ev_queue *qp, gii_event *ev)
{
	uint8 size = qp->buf[qp->tail];

	/* Pull event out of queue.. */
	memcpy(ev, qp->buf + qp->tail, size);

	qp->count--;
	qp->tail += size;

	if (qp->tail > GII_Q_THRESHOLD) {
		qp->tail = 0;
	}
}


/* Release an event from the queue set. Select the earliest one.
   Returns event-size. 0 = fail.
*/
static int
_giiEvQueueRelease(gii_input *inp, gii_event *ev, gii_event_mask mask)
{
	gii_ev_queue *qp = NULL;
	gii_event_mask evm;
	struct timeval t_min;
	int queue;

	GIIDPRINT_EVENTS("_giiEvQueueRelease(%p, %p, 0x%x) called\n",
			 inp, ev, mask);

	evm = mask & inp->queue->seen;

	/* Got nothing.. */
	if (evm == 0) {
		return 0;
	}

	/* Max timestamp.. */
	t_min.tv_sec= 0x7FFFFFFF;
	t_min.tv_usec=0x7FFFFFFF;

	/* Get the specified event out of the queue.  If the user asks
	 * for more than one event type, return the one that has been
	 * waiting the longest.
	 */
	for (queue=0; queue < evLast; queue++) {
		struct gii_ev_queue *qp_tmp;
		
		GIIDPRINT_EVENTS("queue = %p, queue->queues = %p, "
				"queue->queues[queue] = %p\n",
				inp->queue, inp->queue->queues,
				inp->queue->queues[queue]);
		qp_tmp = inp->queue->queues[queue];
		if (qp_tmp && qp_tmp->count && (evm & (1 << queue))) {
			gii_event *e_tmp = (gii_event *)
				(qp_tmp->buf + qp_tmp->tail);
			struct timeval t_tmp = e_tmp->any.time;

			if (t_tmp.tv_sec < t_min.tv_sec || 
			    (t_tmp.tv_sec == t_min.tv_sec &&
                             t_tmp.tv_usec < t_min.tv_usec)) {
				GIIDPRINT_EVENTS("_giiEvQueueRelease: Plausible found.\n");
				qp = qp_tmp;
				t_min = t_tmp;
			}
		}
	}

	/* Shouldn't happen.. */
	LIBGII_ASSERT(qp != NULL, "_giiEvQueueRelease: Arrgghh!! Nothing plausible");
	if (qp == NULL) {
		return 0;
	}

	_giiGetEvent(qp, ev);

	if (qp->count == 0) {
		inp->queue->seen &= ~(1 << ev->any.type);
	}

	GIIDPRINT_EVENTS("Retrieved event type %d, size %d.\n", 
			 ev->any.type, ev->size);

	return ev->size;
}

/* Set all queue entries to the queue. Used when joining inputs.
 */
static void _giiSetQueue(struct gii_input *inp, struct gii_input *set)
{
	struct gii_input *curr = inp;

	GIIDPRINT_EVENTS("_giiSetQueue(%p, %p) called\n", inp, set);

	if (! curr) return;
	do {
		curr->queue     = set->queue;
		curr->safequeue = set->safequeue;
		curr = curr->next;
	} while (curr != inp);	/* looped through once. */
}


/*
******************************************************************************
 These are externally callable by GII modules
******************************************************************************
*/

/* Set up an event
 */
void _giiEventBlank(gii_event *ev, int size)
{
	memset(ev, 0, size);

	ev->any.error  = 0;
	ev->any.origin = GII_EV_ORIGIN_NONE;
	ev->any.target = GII_EV_TARGET_ALL;

	GII_EV_TIMESTAMP(ev);
}


/* Add an event. Return 0 on either success or unrecognized event type,
   return GGI_ENOMEM if the queue can't be allocated, and GGI_EEVOVERFLOW if
   the queue is full.
*/
int _giiEvQueueAdd(gii_input *inp, gii_event *ev)
{
	gii_ev_queue *qp;
	int ret;

	GIIDPRINT_EVENTS("_giiEvQueueAdd(%p, %p) called\n", inp, ev);

	/* Check if type is in range */
	if (ev->any.type >= evLast) {
		GIIDPRINT_EVENTS("_giiEvQueueAdd: bad type: 0x%x\n",
				 ev->any.type );
		return 0;
	}

	/* Pass events through filters if any */
	if (inp->filters) {
		struct gii_filter *filt = inp->filters;
		do {
			if (filt->handler(filt, inp, ev)) {
				/* Event eaten by filter */
				return 0;
			}
			filt = filt->next;
		} while (filt);
	}
	if (_giiglobalfilters) {
		struct gii_filter *filt = _giiglobalfilters;
		do {
			if (filt->handler(filt, inp, ev)) {
				/* Event eaten by filter */
				return 0;
			}
			filt = filt->next;
		} while (filt);
	}

	if (inp->queue->queues[ev->any.type]) {
		qp = inp->queue->queues[ev->any.type];
	} else {
		qp = _giiEvQueueSetup();
		if (qp == NULL) return GGI_ENOMEM;
		inp->queue->queues[ev->any.type] = qp;
	}

	GIIDPRINT_EVENTS("Adding event type %d, size %d at pos %d\n",
			 ev->any.type, ev->size, qp->count);

	ret = _giiAddEvent(qp, ev);
	if (ret != 0) return ret;

	inp->queue->seen |= (1 << ev->any.type);

	return 0;
}


int _giiSafeAdd(struct gii_input *inp, gii_event *ev)
{
	int ret = 0;
#ifdef HAVE_SIGPROCMASK
	sigset_t blockset, oldset;
	
	/* Signals? We don't need no stinking signals! */
	sigfillset(&blockset);
	sigprocmask(SIG_BLOCK, &blockset, &oldset);
#endif
	ggLock(_gii_safe_lock);

	if (!inp->safequeue && (inp->safequeue = _giiEvQueueSetup()) == NULL) {
		ret = GGI_ENOMEM;
	} else {
		_giiAddEvent(inp->safequeue, ev);
		inp->cache->havesafe = 1;
		GIIDPRINT_EVENTS("_giiSafeAdd added event type: 0x%x, size: %d"
				 " at: %p, %p\n",
				 ev->any.type, ev->size, inp->safequeue->head,
				 inp->safequeue->tail);
	}		

	ggUnlock(_gii_safe_lock);
#ifdef HAVE_SIGPROCMASK
	sigprocmask(SIG_SETMASK, &oldset, NULL);
#endif
	return ret;
}


int _giiSafeMove(struct gii_input *toinp, struct gii_input *frominp)
{
	int ret = 0;
#ifdef HAVE_SIGPROCMASK
	sigset_t blockset, oldset;
	
	/* Signals? We don't need no stinking signals! */
	sigfillset(&blockset);
	sigprocmask(SIG_BLOCK, &blockset, &oldset);
#endif
	ggLock(_gii_safe_lock);

	GIIDPRINT_EVENTS("_giiSafeMove moving %d events\n",
			 frominp->safequeue->count);
	while (frominp->safequeue->count) {
		ret = _giiEvQueueAdd(toinp, _giiPeekEvent(frominp->safequeue));
		if (ret != 0) {
			goto safemove_finish;
		}
		_giiDeleteEvent(frominp->safequeue);
		GIIDPRINT_EVENTS("_giiSafeMove stored event\n");
	}
	frominp->cache->havesafe = 0;

  safemove_finish:
	ggUnlock(_gii_safe_lock);
#ifdef HAVE_SIGPROCMASK
	sigprocmask(SIG_SETMASK, &oldset, NULL);
#endif
	return ret;
}


/* Allocate memory for an input descriptor and initialize it.
   It also allocates an event queue.
 */
struct gii_input *_giiInputAlloc(void)
{
	struct gii_input *ret;

	/* Allocate memory for input descriptor.
	 */
	ret = malloc(sizeof(gii_input));
	if (ret == NULL) return ret;
	ret->cache = malloc(sizeof(gii_inputchain_cache));
	if (ret->cache == NULL) {
		free(ret);
		return NULL;
	}
	if (_giiEvQueueAllocate(ret) != 0) {
		free(ret->cache);
		free(ret);
		return NULL;
	}

	ret->version = GII_VERSIONCODE;
	ret->mutex = NULL;
	ret->next = ret->prev = ret;	/* Ring structure ... self<->self */
	ret->dlhand = NULL;
	ret->filters = NULL;
	ret->devinfo = NULL;

	ret->origin = _gii_origin_count++;

	ret->maxfd = 0;
	FD_ZERO(&(ret->fdset));
	ret->curreventmask = 0;		/* The target should set those. */
	ret->targetcan     = 0;		/* If it doesn't, it is broken. */
	ret->flags         = 0;
	ret->safequeue = NULL;

	ret->cache->count = 1;		/* Usage count */
	ret->cache->maxfd = 0;
	FD_ZERO(&(ret->cache->fdset));
	ret->cache->eventmask = 0;
	ret->cache->inputcan  = 0;
	ret->cache->flags     = 0;
	ret->cache->havesafe  = 0;

	ret->GIIeventpoll = NULL;
	ret->GIIsendevent = NULL;
	ret->GIIseteventmask   = _GIIstdseteventmask;
	ret->GIIgeteventmask   = _GIIstdgeteventmask;
	ret->GIIgetselectfdset = _GIIstdgetselectfd;
	ret->GIIclose = NULL;
	
	return ret;
}

void _giiInputFree(struct gii_input *inp)
{
	if (inp->queue) _giiEvQueueDestroy(inp);
	if (inp->cache) {
		inp->cache->count--;
		if (inp->cache->count == 0) {
			free(inp->cache);
		}
	}
	free(inp);
}
	
/* Update cache data for an input chain
 */
void _giiUpdateCache(gii_input *inp)
{
	struct gii_input *curr = inp;
	fd_set	hlpfd;
	int i;
	
	GIIDPRINT_CORE("_giiUpdateCache(%p) called\n", inp);

	inp->cache->maxfd = 0;
	FD_ZERO(&inp->cache->fdset);
	inp->cache->eventmask = 0;
	inp->cache->inputcan  = 0;
	inp->cache->flags     = 0;
	inp->cache->havesafe  = 0;

	do {
		if (curr->GIIgetselectfdset) {
			int sourcemax = curr->GIIgetselectfdset(curr, &hlpfd);

			for (i = 0; i < sourcemax; i++) {
				if (FD_ISSET(i, &hlpfd)) {
					GIIDPRINT_EVENTS("Found fd: %d \n", i);

					FD_SET(i, &inp->cache->fdset);
				}
			}
			if (sourcemax > inp->cache->maxfd) {
				inp->cache->maxfd = sourcemax;
			}
		}

		if (curr->GIIgeteventmask) {
			inp->cache->eventmask 
				|= curr->GIIgeteventmask(curr);
		}

		inp->cache->inputcan |= curr->targetcan;
		inp->cache->flags |= curr->flags;

		if (curr->safequeue && curr->safequeue->count) {
			inp->cache->havesafe = 1;
		}

		curr = curr->next;
	} while (curr != inp);	/* looped through once. */
}


/* Tests all possible sources for events that match mask.
   It returns a mask of all newly acquired events.
 */
gii_event_mask
_giiPollall(struct gii_input *inp, gii_event_mask mask, void *arg)
{
	struct gii_input *curr = inp;
	gii_event_mask retmask = 0;
	
	GIIDPRINT_EVENTS("_giiPollAll(%p, 0x%x, %p) called\n", inp, mask, arg);

	if (! curr || ! (curr->cache->eventmask & mask)) {
		return 0;
	}

	do {
		if ((curr->curreventmask & mask) && curr->GIIeventpoll) {
			/* This is expected to do the following:
			   1. queue all pending events.
			   2. return the or-ed mask of all queued events
			*/
			retmask |= (curr->GIIeventpoll(curr, arg) & mask);
		}
		curr = curr->next;

	} while (curr != inp);	/* looped through once. */

	return retmask;
}


/*
 * ** Opening/Closing/Joining of sources **
 */

struct gii_input *giiOpen(const char *input,...)
{
	struct gii_input *ret = NULL;
	va_list	drivers;
	void *argptr;
	char target[1024];
	char *args;
	int err;

	if (input == NULL) {
		input = getenv("GII_INPUT");
		if (input == NULL) {
			return NULL;
		}
		argptr = NULL;
	} else {
		va_start(drivers,input);
		argptr = va_arg(drivers,void *);
		va_end(drivers);
	}

	while (1) {
		struct gii_input *inp;
		
		input = ggParseTarget(input, target, 1024);

		if (input == NULL) break;

		if (*target == '\0') {
			fprintf(stderr, "giiOpen: missing input descriptor\n");
			break;
		}

		args = strchr(target, ':');

		if (args != NULL) {
			*args++ = '\0';
		} else {
			args = "";
		}

		GIIDPRINT_CORE("Allocating input structure\n");
		
		inp = _giiInputAlloc();
		if (inp == NULL) break;

		GIIDPRINT_LIBS("giiOpen adding \"%s\", \"%s\", %p\n",
			       target, args, argptr);
		
		/* Leave space for up to 256 subsystems ...
		   I don't think we will wrap around - will we ? */
		_gii_origin_count += GII_MAXSUBLIBS;	/* Start at next boundary */
		_gii_origin_count &= GII_MAINMASK;
		_gii_origin_count &= ~GII_EV_ORIGIN_SENDEVENT;

		inp->dlhand = _giiLoadDL(target, NULL);
		GIIDPRINT_LIBS("_giiLoadDL returned %p\n", inp->dlhand);
		if (inp->dlhand == NULL) {
			_giiInputFree(inp);
		} else {
			giifunc_inputinit *init = inp->dlhand->init;
			err = init(inp, args, argptr);
			GIIDPRINT_LIBS("%d=dlh->init(%p,\"%s\",%p) - %s\n",
				       err, inp, args, argptr, target);
			if (err) {
				_giiCloseDL(inp->dlhand);
				free(inp->dlhand);
				_giiInputFree(inp);
			} else {
				inp->dlhand->identifier = ret;
				if (ret == NULL) {
					ret = inp;
				} else {
					ret = giiJoinInputs(ret, inp);
				}
			}
		}
		
		while (*input && isspace((int)*input)) input++;

		if (*input == '\0') {
			break;
		}

		if (*input != ':') {
			fprintf(stderr,
				"giiOpen: expecting ':' between targets\n");
			return ret;
		}

		input++;  /* skip ':' */
	}

	if (ret) {
		_giiUpdateCache(ret);
	}

	return ret;
}

int giiClose(struct gii_input *inp)
{
	struct gii_input *curr = inp;
	int rc = -1;

	GIIDPRINT_LIBS("giiClose(%p) called\n", inp);

	if (! curr) return GGI_EARGINVAL;

	_giiEvQueueDestroy(inp);	/* This destroys _all_ queues ! */

	do {
		curr->queue = NULL;	/* For better error catching. */

		if (curr->GIIclose) {
			rc = curr->GIIclose(curr);
		}

		giiDetachFilters(curr);

		if (curr->dlhand) {
			_giiCloseDL(curr->dlhand);
			free(curr->dlhand);
		}
		curr = curr->next;
		_giiInputFree(curr->prev);
	} while (curr!=inp);	/* looped through once. */

	return rc;
}

/* Take two inputs and merge them together. For the program, this is as if
   inp2 has been giiClosed() and inp has taken over all of its properties.
 */
struct gii_input *giiJoinInputs(struct gii_input *inp, struct gii_input *inp2)
{
	struct gii_input *curr;
	struct timeval tv={ 0,0 };
	 
	GIIDPRINT_EVENTS("giiJoinInputs(%p, %p) called\n", inp, inp2);

	if (!inp) {
		if (inp2) _giiUpdateCache(inp2);
		return inp2;
	}
	if (!inp2) {
		if (inp) _giiUpdateCache(inp);
		return inp;
	}
	
	/* Catch weird case */
	if (inp == inp2) return inp;

	/* First propagate pending events from the second source to the
	   primary queue. */
	while (giiEventPoll(inp2, emAll, &tv)) {
		gii_event ev;
		GIIDPRINT_CORE("Fetching event from %p\n", inp2);
		giiEventRead(inp2, &ev, emAll);
		GIIDPRINT_CORE("Storing event in %p\n", inp);
		_giiEvQueueAdd(inp, &ev);        /* Post it */
	}
	if (inp2->safequeue && inp2->safequeue->count) {
		_giiSafeMove(inp, inp2);
	}
		
	_giiEvQueueDestroy(inp2);	/* Destroy inp2 queue */
	_giiSetQueue(inp2, inp);	/* Set inp queue instead */

	inp2->prev->next = inp ->next;
	inp ->next->prev = inp2->prev;
	inp ->next = inp2;
	inp2->prev = inp;

	/* Merge caches together */
	curr = inp->next;
	do {
		if (curr->cache != inp->cache) {
			curr->cache->count--;
			if (curr->cache->count == 0) {
				free(curr->cache);
			}
			curr->cache = inp->cache;
			inp->cache->count++;
		}
		curr = curr->next;
	} while (curr != inp);
	_giiUpdateCache(inp);

	return inp;
}


int giiEventsQueued(struct gii_input *inp, gii_event_mask mask)
{
	int count = 0;
	int i;
	
	mask &= inp->queue->seen;
	for (i = 0; mask; i++, mask >>= 1) {
		if ((mask & 1)) {
			count += inp->queue->queues[i]->count;
		}
	}
	
	return count;
}


int giiEventRead(struct gii_input *inp, gii_event *ev, gii_event_mask mask)
{
	if (! (mask & inp->queue->seen)) {
		/* Block until an event comes in */
		giiEventPoll(inp, mask, NULL);
	}
	return _giiEvQueueRelease(inp, ev, mask);
}


/*
 * ** Event Masks **
 */

int giiSetEventMask(struct gii_input *inp, gii_event_mask evm)
{
	struct gii_input *curr = inp;
	int rc = -1;
	int i;

	GIIDPRINT_EVENTS("GIIseteventmask(%p, 0x%x) called\n", inp, evm);

	if (! curr) return GGI_EARGINVAL;

	/* Tell all the sources
	 */
	do {
		if (curr->GIIseteventmask)
			rc = curr->GIIseteventmask(curr, evm);
		curr = curr->next;

	} while (curr != inp);	/* looped through once. */

	/* Update the cache */
	_giiUpdateCache(inp);

	/* Flush any events whose bit is 0 in the new mask.
	 * Is that really desireable ? Andy
	 */
	for (i=0; i < evLast; i++) {
		if (((evm & (1 << i)) == 0) && inp->queue->queues[i]) {
			inp->queue->queues[i]->head  = 0;
			inp->queue->queues[i]->tail  = 0;
			inp->queue->queues[i]->count = 0;
			inp->queue->seen&=~(1 << i);	/* Not seen ! */
		}
	}

	return rc;
}

gii_event_mask giiGetEventMask(struct gii_input *inp)
{
	return inp->cache->eventmask;
}

int giiEventSend(struct gii_input *inp, gii_event *event)
{
	struct gii_input *curr = inp;

	GII_EV_TIMESTAMP(event);

	LIBGII_APPASSERT(inp != NULL, "giiEventSend: inp is NULL");
	
	/* FIXME! We should alow this to be or-ed in */
	event->any.origin = GII_EV_ORIGIN_SENDEVENT;

	/* Pass to filters if any */
	if (inp->filters) {
		struct gii_filter *filt = inp->filters;
		do {
			/* Notify all filtes that care */
			if (filt->sendevent) {
				if (event->any.target == GII_EV_TARGET_ALL) {
					filt->sendevent(curr, event);
#if 0
				} else if ((event->any.target&GII_MAINMASK) 
						== (curr->origin&GII_MAINMASK)) {
#else
				} else if (event->any.target == curr->origin) {
#endif
					return filt->sendevent(curr, event);
				}
			}
			filt = filt->next;
		} while (filt);
	}
	if (_giiglobalfilters) {
		struct gii_filter *filt = _giiglobalfilters;
		do {
			/* Notify all filtes that care */
			if (filt->sendevent) {
				if (event->any.target == GII_EV_TARGET_ALL) {
					filt->sendevent(curr, event);
#if 0
				} else if ((event->any.target&GII_MAINMASK) 
						== (curr->origin&GII_MAINMASK)) {
#else
				} else if (event->any.target == curr->origin) {
#endif
					return filt->sendevent(curr, event);
				}
			}
			filt = filt->next;
		} while (filt);
	}
	do {
		/* Notify all clients that care */
		if (curr->GIIsendevent) {
			if (event->any.target == GII_EV_TARGET_ALL) {
				curr->GIIsendevent(curr, event);
#if 0
				} else if ((event->any.target&GII_MAINMASK) 
						== (curr->origin&GII_MAINMASK)) {
#else
				} else if (event->any.target == curr->origin) {
#endif
				return curr->GIIsendevent(curr, event);
			}
		}
		curr = curr->next;
	} while(curr != inp);	/* looped through once. */

	if (event->any.target != GII_EV_TARGET_ALL) {
		return GGI_EEVNOTARGET;
	}
	return _giiEvQueueAdd(inp, event);
}

void giiPanic(char *format, ...)
{
	va_list ap;

	va_start(ap, format);
	vfprintf(stderr, format, ap);
	fflush(stderr);
	va_end(ap);

	while(giiExit() > 0);	/* kill all instances ! */
	exit(1);
}


struct gii_filter *
giiFilterOpen(const char *filter, const char *args, void *argptr)
{
	struct gii_filter  *ret;
	giifunc_filterinit *init;
	int err;

	GIIDPRINT_LIBS("_giiFilterLoad(\"%s\", \"%s\", %p) called\n",
		       filter, args, argptr);
	
	ret = malloc(sizeof(struct gii_filter));
	if (ret == NULL) return NULL;

	ret->version = 0;
	ret->next    = NULL;
	ret->prev    = NULL;
	ret->sendevent = NULL;
                                                                                   
	ret->dlhand = _giiLoadDL(filter, NULL);
	GIIDPRINT_LIBS("_giiLoadDL returned %p\n", ret->dlhand);
	if (ret->dlhand == NULL) {
		free(ret);
		return NULL;
	}
	ret->origin  = _gii_origin_count++;
	/* Leave space for up to GII_MAXSUBLIBS subsystems ...
	   I don't think we will wrap around - will we ? */
	_gii_origin_count += GII_MAXSUBLIBS;     /* Start at next boundary */
	_gii_origin_count &= GII_MAINMASK;
	_gii_origin_count &= ~GII_EV_ORIGIN_SENDEVENT;
	
	init = ret->dlhand->init;
	err = init(ret, args, argptr);
	GIIDPRINT_LIBS("_giiFilterLoad: %d = init(%p, \"%s\", %p) - %s\n",
		       err, ret, args, argptr, filter);
	if (err) {
		_giiCloseDL(ret->dlhand);
		free(ret->dlhand);
		free(ret);
		return NULL;
	}
	ret->dlhand->identifier = ret;
	
	ret->count = 0;

	return ret;
}


int giiFilterClose(struct gii_filter *filt)
{
	int rc = 0;

	GIIDPRINT_LIBS("giiFilterClose(%p) called \n", filt);

	if (filt->close) {
		rc = filt->close(filt);
	}
	if (filt->dlhand) {
		_giiCloseDL(filt->dlhand);
		free(filt->dlhand);
	}
	free(filt);

	return rc;
}


struct gii_filter *
giiFilterListOpen(const char *str)
{
	struct gii_filter *curr = NULL, *ret = NULL;
	char target[1024];
	char *args;

	if (str == NULL) return NULL;

	GIIDPRINT_CORE("giiFilterListOpen(\"%s\") called\n", str);

	while (1) {
		struct gii_filter *filt;
		
		str = ggParseTarget(str, target, 1024);

		if (str == NULL) return ret;

		if (*target == '\0') {
			fprintf(stderr, "giiFilterListOpen: Missing filter descriptor !\n");
			return ret;
		}

		args = strchr(target, ':');

		if (args != NULL) {
			*args++ = '\0';
		} else {
			args = "";
		}

		GIIDPRINT_LIBS("giiFilterListOpen adding \"%s\", \"%s\")\n",
			       target, args);

		filt = giiFilterOpen(target, args, NULL);
		
		if (filt != NULL) {
			if (ret == NULL) {
				ret = curr = filt;
			} else {
				curr->next = filt;
				curr = filt;
			}
		}

		while (*str && isspace((int)*str)) str++;

		if (*str == '\0') {
			break;
		}

		if (*str != ':') {
			fprintf(stderr, "giiFilterListOpen: expecting ':' "
				"between targets.\n");
			return ret;
		}

		str++;  /* skip ':' */
	}

	return ret;
}


int giiAttachFilter(struct gii_input *inp, struct gii_filter *filt)
{
	struct gii_input *curr = inp;
	
	do {
		if (curr->filters == NULL) {
			curr->filters = filt;
		} else {
			struct gii_filter *currfilt = curr->filters;
			while (currfilt->next != NULL) {
				currfilt = currfilt->next;
			}
			currfilt->next = filt;
		}
		filt->count++;

		curr = curr->next;
	} while (curr != inp);

	return 0;
}


/* Detach all filters from an input source.
   Returns number of filters detached.
*/
int giiDetachFilters(struct gii_input *inp)
{
	struct gii_input *currinp = inp;
	int count = 0;
	
	do {
		struct gii_filter *currfilt = currinp->filters;
		
		while (currfilt != NULL) {
			struct gii_filter *next = currfilt->next;
			currfilt->count--;
			if (currfilt->count == 0) {
				giiFilterClose(currfilt);
				count++;
			}
			currfilt = next;
		}
		currinp->filters = NULL;
		currinp = currinp->next;
	} while (currinp != inp);

	return count;
}

static gii_deviceinfo *giiFindDeviceInfo(gii_input_t inp, uint32 origin)
{
	struct gii_input *curr = inp;
#if 0
	/* Pass to filters if any */
	if (inp->filters) {
		struct gii_filter *filt = inp->filters;
		do {
			/* Notify all filtes that care */
			if (filt->sendevent) {
				if (event->any.target == GII_EV_TARGET_ALL) {
					filt->sendevent(curr, event);
#if 0
				} else if ((event->any.target&GII_MAINMASK) 
						== (curr->origin&GII_MAINMASK)) {
#else
				} else if (event->any.target == curr->origin) {
#endif
					return filt->sendevent(curr, event);
				}
			}
			filt = filt->next;
		} while (filt);
	}
	if (_giiglobalfilters) {
		struct gii_filter *filt = _giiglobalfilters;
		do {
			/* Notify all filtes that care */
			if (filt->sendevent) {
				if (event->any.target == GII_EV_TARGET_ALL) {
					filt->sendevent(curr, event);
#if 0
				} else if ((event->any.target&GII_MAINMASK) 
						== (curr->origin&GII_MAINMASK)) {
#else
				} else if (event->any.target == curr->origin) {
#endif
					return filt->sendevent(curr, event);
				}
			}
			filt = filt->next;
		} while (filt);
	}
#endif

	do {
		if (curr->origin==origin)
			return curr->devinfo;
		curr = curr->next;
	} while(curr != inp);	/* looped through once. */
	return NULL;
}

int	     giiQueryDeviceInfo(gii_input_t inp, uint32 origin, gii_cmddata_getdevinfo *info)
{
	gii_deviceinfo *di=giiFindDeviceInfo(inp,origin);
	if (di) {
		*info=*di->dev;return 0;
	}
	return -1;
}

int	     giiQueryValInfo   (gii_input_t inp, uint32 origin, uint32 valnumber, gii_cmddata_getvalinfo *info)
{
	gii_deviceinfo *di=giiFindDeviceInfo(inp,origin);
	if (di) {
		*info=di->val[valnumber];return 0;
	}
	return -1;
}

