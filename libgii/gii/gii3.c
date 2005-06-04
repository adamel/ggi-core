/* $Id$
******************************************************************************

   new LibGII implementation
   
   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1998 Jim Ursetto	[jim.ursetto@ggi-project.org]
   Copyright (C) 1998 Andrew Apted	[andrew.apted@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2005 Eric Faurot	[eric.faurot@gmail.com]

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

#include "config.h"
#include "gii-internal.h"

#include <ggi/gg.h>
#include <ggi/gg-api.h>
#include <ggi/internal/gii_debug.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>

#ifdef HAVE_STRINGS_H
#include <strings.h>
#endif

#ifdef HAVE_SIGNAL_H
#include <signal.h>
#endif

/*
******************************************************************************
 Exported variables
******************************************************************************
*/

/*
******************************************************************************
 Static variables
******************************************************************************
*/

static int      _gii_threadsafe   = 0;
static void    *_gii_event_lock	  = NULL;
static void    *_gii_confhandle	  = NULL;

#define GII_INPUT(stem) STEM_API_DATA(stem,(&_gii_api),struct gii_input*)

static int _giiAttach(struct gg_api*, struct gg_stem *);
static int _giiDetach(struct gg_api*, struct gg_stem *);

static struct gg_api _gii_api = GG_API_INITIALIZER(
	"gii",
	GG_API_VERSION(3,0,0,0),
	sizeof(struct gii_input),
	GG_API_OPS(_giiAttach,_giiDetach,NULL,NULL)
	);

/*
******************************************************************************
 Internal helpers
******************************************************************************
*/

/* Make event timestamps strictly monotonic.
 */
static inline void
_giiEvTimestamp(gii_event *ev)
{
	static struct timeval last_event = { 0, 0 };
	
	if(_gii_threadsafe)
		ggLock(_gii_event_lock);
	
	ggCurTime(&(ev->any.time));
	if((ev->any.time.tv_sec > last_event.tv_sec)
	   || ((ev->any.time.tv_sec == last_event.tv_sec)
	       && (ev->any.time.tv_usec > last_event.tv_usec)))
	{
		last_event = ev->any.time;
	}
	else {
		if(++last_event.tv_usec >= 1000000) {
			last_event.tv_usec -= 1000000;
			++last_event.tv_sec;
		}
		ev->any.time = last_event;
	}

	if(_gii_threadsafe)
		ggUnlock(_gii_event_lock);
}


/*
******************************************************************************
 EvQueue mechanisms
******************************************************************************
*/

/* Allocate an event queue
 */
static struct gii_ev_queue *
_giiEvQueueSetup(void)
{
	struct gii_ev_queue *qp;
	
	DPRINT_CORE("_giiEvQueueSetup() called\n");
	
	if ((qp = calloc(1,sizeof(*qp))) == NULL)
		return NULL;
	
	DPRINT_CORE("_giiEvQueueSetup alloced %p\n", qp);
	
	return qp;
}

/* Destroy the queue for that input. Set pointer to NULL to catch late calls.
 */
static void
_giiEvQueueDestroy(struct gii_input *inp)
{
	int queue;
	
	DPRINT_CORE("_giiEvQueueDestroy(%p) called\n", inp);
	
	if (inp->queue) {
		DPRINT_CORE("Destroying %p, %p\n",
			    inp->queue, inp->queue->queues);
		for (queue = 0; queue < evLast; queue++) {
			DPRINT2_CORE("_giiEvQueueDestroy going %d, %p\n",
				     queue, inp->queue->queues[queue]);
			if (inp->queue->queues[queue])
				free(inp->queue->queues[queue]);
		}
		if (inp->queue->mutex)
			ggLockDestroy(inp->queue->mutex);
		free(inp->queue);
		inp->queue = NULL;	/* Assure segfault ... */
	}
	
	DPRINT_CORE("_giiEvQueueDestroy done\n");
}

/* Allocate the queue for that input. Individual queues are created on demand.
 */
static int
_giiEvQueueAllocate(struct gii_input *inp)
{
	struct gii_ev_queue_set *qset;
	
	DPRINT_EVENTS("_giiEvQueueAllocate(%p) called\n", inp);
	
	if((qset = calloc(1,sizeof(*qset))) == NULL)
		return GGI_ENOMEM;
	
	if ((qset->mutex = ggLockCreate()) == NULL) {
		free(qset);
		return GGI_EUNKNOWN;
	}
	
	inp->queue = qset;
	
	DPRINT_EVENTS("Got queue_set: %p\n", inp->queue);
	
	return 0;
}

/* Add event to a queue
 */
static inline int
_giiAddEvent(struct gii_ev_queue *qp, gii_event *ev)
{
	if (qp->head < qp->tail) {
		if ((unsigned)(qp->tail - qp->head - 1) < ev->size) {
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
 * WARNING: The returned pointer may be misaligned.
 *   Use it in conjunction with memcpy(3) to ensure
 *   aligned memory access.
 *   Some platforms (i.e. NetBSD/sparc64) rely on this.
 */
static inline gii_event *
_giiPeekEvent(struct gii_ev_queue *qp)
{
	return (gii_event*)(qp->buf + qp->tail);
}


/* Delete event at tail of queue
 */
static inline void
_giiDeleteEvent(struct gii_ev_queue *qp)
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
_giiGetEvent(struct gii_ev_queue *qp, gii_event *ev)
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

static int
_giiEvQueueAdd(struct gii_input *inp, gii_event *ev)
{
	struct gii_ev_queue *qp;
	struct gii_source *src;
	int ret;
	
	DPRINT_EVENTS("_giiEvQueueAdd(%p, %p) called\n", src, ev);
	
	if(src == NULL)
		return GGI_EARGINVAL;
	
	/* Check if type is in range */
	if (ev->any.type >= evLast) {
		DPRINT_EVENTS("bad event type: 0x%x\n", ev->any.type );
		return 0;
	}
	
	/* Tell all the filters */
	FOREACH_SOURCE(src, inp)
		if (src->ops.filter)
			if (src->ops.filter(src, ev))
				/* Event eaten by filter */
				return 0;
	
	if (_gii_threadsafe)
		ggLock(inp->queue->mutex);
	
	if (inp->queue->queues[ev->any.type])
		qp = inp->queue->queues[ev->any.type];
	else {
		qp = _giiEvQueueSetup();
		if (qp == NULL) {
			if (_gii_threadsafe) ggUnlock(inp->queue->mutex);
			return GGI_ENOMEM;
		}
		inp->queue->queues[ev->any.type] = qp;
	}
	
	DPRINT_EVENTS("Adding event type %d, size %d at pos %d\n",
		      ev->any.type, ev->size, qp->count);
	
	ret = _giiAddEvent(qp, ev);
	if (ret != 0) {
		if (_gii_threadsafe)
			ggUnlock(inp->queue->mutex);
		return ret;
	}
	
	inp->queue->seen |= (1 << ev->any.type);
	
	if (_gii_threadsafe) {
		/* Notify any other threads which may be blocking on
		   this input */
		/* _giiAsyncNotify(inp); */
		ggUnlock(inp->queue->mutex);
	}
	
	return 0;
}

/* Release an event from the queue set. Select the earliest one.
   Returns event-size. 0 = fail.
*/
static int
_giiEvQueueRelease(struct gii_input *inp,
		   gii_event *ev,
		   gii_event_mask mask)
{
	struct gii_ev_queue *qp = NULL;
	gii_event_mask evm;
	struct timeval t_min;
	int queue;
	
	DPRINT_EVENTS("_giiEvQueueRelease(%p, %p, 0x%x) called\n",
		      inp, ev, mask);
	
	if (_gii_threadsafe)
		ggLock(inp->queue->mutex);
	
	evm = mask & inp->queue->seen;
	
	/* Got nothing.. */
	if (evm == 0) {
		if (_gii_threadsafe)
			ggUnlock(inp->queue->mutex);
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
		
		DPRINT2_EVENTS("queue = %p, queue->queues = %p, "
			       "queue->queues[queue] = %p\n",
			       inp->queue, inp->queue->queues,
			       inp->queue->queues[queue]);
		qp_tmp = inp->queue->queues[queue];
		if (qp_tmp && qp_tmp->count && (evm & (1 << queue))) {
			uint8 *e_tmp = (uint8 *)_giiPeekEvent(qp_tmp);
			struct timeval t_tmp;
			
			/* Assure aligned memory access. Some platforms
			 * (i.e. NetBSD/sparc64) rely on this.
			 */
			memcpy(&t_tmp,
			       e_tmp + ((int)&(((gii_event*)0)->any.time)),
			       sizeof(struct timeval));
			
			if (t_tmp.tv_sec < t_min.tv_sec || 
			    (t_tmp.tv_sec == t_min.tv_sec &&
                             t_tmp.tv_usec < t_min.tv_usec)) {
				DPRINT2_EVENTS("_giiEvQueueRelease: Plausible found.\n");
				qp = qp_tmp;
				t_min = t_tmp;
			}
		}
	}
	
	/* Shouldn't happen.. */
	LIB_ASSERT(qp != NULL, "_giiEvQueueRelease: Arrgghh!! Nothing plausible");
	if (qp == NULL) {
		if (_gii_threadsafe)
			ggUnlock(inp->queue->mutex);
		return 0;
	}
	
	_giiGetEvent(qp, ev);
	
	if (qp->count == 0) {
		inp->queue->seen &= ~(1 << ev->any.type);
	}
	
	if (_gii_threadsafe)
		ggUnlock(inp->queue->mutex);
	
	DPRINT_EVENTS("Retrieved event type %d, size %d.\n", 
		      ev->any.type, ev->size);
	
	return ev->size;
}

static void 
_giiCloseSource(struct gii_source *src)
{
	/* XXX remove all devices */
	/* XXX remove all events  */
	
	if(src->ops.close)
		src->ops.close(src);
	
	ggDelScope(src->scope);
}

/* Tests all possible sources for events that match mask.
   It returns a mask of all newly acquired events.
 */
static gii_event_mask
_giiPollall(struct gii_input *inp, gii_event_mask mask, void *arg)
{
	gii_event_mask retmask = 0;
	
	return retmask;
	inp = NULL;
	mask = 0;
	arg = NULL;
}

static struct gii_device *
_giiFindDevice(struct gii_input *inp, uint32 origin)
{
	struct gii_source *src;
	struct gii_device *dev;
	
	FOREACH_SOURCE(src, inp) {
		if (GII_SAMESOURCE(src->origin,origin)) {
			FOREACH_DEVICE(dev, src)
				if (dev->origin == origin)
					return dev;
		}
		break;
	}
	
	return NULL;
}

/* Default devinfo sender
 * Most input targets implement the devinfo sender in this way.
 * It is static, and will be set by default on the source,
 * If the source wants to chaneg it but also needs the default
 * as fall back, it must keep a reference to it.
 */
static int
_giiStdSendDevInfo(struct gii_source *src,
		   gii_cmddata_getdevinfo *data)
{
	gii_event ev;
	gii_cmddata_getdevinfo *dinfo;
	
	int size = sizeof(gii_cmd_nodata_event) +
		sizeof(gii_cmddata_getdevinfo);
	
	DPRINT_EVENTS("_giiStdSendDevInfo(%p, %p\n)", src, data);
	
	giiEventBlank(&ev, size);
	
	ev.any.size	= size;
	ev.any.type	= evCommand;
	ev.any.origin	= src->origin;
	ev.cmd.code	= GII_CMDCODE_GETDEVINFO;
	
	dinfo = (gii_cmddata_getdevinfo *) ev.cmd.data;
	*dinfo = *data;
	
	return _giiEvQueueAdd(src->inp, &ev);
}

/* Default valuator sender
 * Most input targets implement the valuator sender in this way.
 */
static int
_giiStdSendValEvent(struct gii_source *src,
		    gii_cmddata_getvalinfo *vi,
		    int val,
		    int maxval)
{
	gii_cmddata_getvalinfo *VI = NULL;
	gii_event ev;
	size_t size;
	
	DPRINT_EVENTS("_giiStdSendValEvent(%p, %p, %i, %i) called\n",
		      src, VI, val, maxval);
	
	if (val >= maxval) return GGI_EARGINVAL;
	
	size = sizeof(gii_cmd_nodata_event) + sizeof(gii_cmddata_getvalinfo);
	
	giiEventBlank(&ev, size);
	
	ev.any.size	= size;
	ev.any.type	= evCommand;
	ev.any.origin	= src->origin;
	ev.cmd.code	= GII_CMDCODE_GETVALINFO;
	
	VI = (gii_cmddata_getvalinfo *) ev.cmd.data;
	
	*VI = vi[val];
	
	return _giiEvQueueAdd(src->inp, &ev);
}

/* Allocate memory for an input descriptor and initialize it.
 * It also allocates an event queue.
 */
static int
_giiAttach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp = GII_INPUT(stem);
	int err;
	
	if ((err = _giiEvQueueAllocate(inp)) != 0)
		return err;
	
	if (_gii_threadsafe)
		inp->mutex = ggLockCreate();
	
	GG_LIST_INIT(&inp->sources);
	
	return GGI_OK;
}


/* Frees an input
 */
static int
_giiDetach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_source *src, *nxt;
	struct gii_input *inp = GII_INPUT(stem);
	
	if (inp->queue)
		_giiEvQueueDestroy(inp);
	
	/* Free the associated device info structures */
	
	for(src  = GG_LIST_FIRST(&inp->sources);
	    src != NULL;  /* GG_LIST_END(&inp->sources); */
	    src  = nxt) {
		nxt = GG_LIST_NEXT(src, sources);
		_giiCloseSource(src);
		free(src);
	}
	
	if (inp->mutex) 
		ggLockDestroy(inp->mutex);
	
	return GGI_OK;
}

/*
******************************************************************************
 Module API
******************************************************************************
*/

/* Set up an event
 */
void
giiEventBlank(gii_event *ev, size_t size)
{
	memset(ev, 0, size);
	
	/*
	ev->any.error  = 0;
	ev->any.origin = GII_EV_ORIGIN_NONE;
	ev->any.target = GII_EV_TARGET_ALL;
	*/
	
	_giiEvTimestamp(ev);
}

/* Add a new device to an input source and
 * return its origin, or 0 on error.
 */
uint32
giiAddDevice(struct gii_source *src,
	     gii_cmddata_getdevinfo  *devinfo,
	     gii_cmddata_getvalinfo  *valinfo)
{
	struct gii_device *dev;
	
	if((src->origin & GII_DEVICEMASK) == GII_DEVICEMASK )
		return 0;
	
	if((dev = calloc(1, sizeof(*dev))) == NULL)
		return 0;
	
	dev->devinfo = devinfo;
	dev->valinfo = valinfo;
	dev->origin = src->origin++;
	
	ADD_DEVICE(dev, src);
	
	return dev->origin;
}

/*
  Remove a device given by its origin.
  
  return GGI_OK, or GGI_ENOTFOUND if no device match the origin.
  
*/
int
giiDelDevice(struct gii_source *src, uint32 origin)
{
	
	struct gii_device *dev;
	
	FOREACH_DEVICE(dev, src)
		if (dev->origin == origin) {
			REM_DEVICE(dev, src);
			free(dev);
			
			/* XXX update the input */
			
			return GGI_OK;
		}
	
	return GGI_ENOTFOUND;
}


/* Add an event. Return 0 on either success or unrecognized event type,
   return GGI_ENOMEM if the queue can't be allocated, and GGI_EEVOVERFLOW if
   the queue is full.
*/
int
giiPushEvent(struct gii_source *src, gii_event *ev)
{
	
	DPRINT_EVENTS("giiPushEvent(%p, %p) called\n", src, ev);
	
	return _giiEvQueueAdd(src->inp, ev);
}

int
giiPollOnFD(struct gii_source *src, int fd, int mode)
{
#ifdef GII_POLL_FD
#else  /* GII_POLL_FD */
	DPRINT_CORE("fd events not implemented\n");
	return -1;
#endif /* GII_POLL_FD */
}

int giiPollOnSignal(struct gii_source * src, int sig)
{
#ifdef GII_POLL_SIGNAL
#else  /* GII_POLL_SIGNAL */
	DPRINT_CORE("signal events not implemented\n");
	return -1;
#endif /* GII_POLL_SIGNAL */
}

int
giiPollOnTimeout(struct gii_source *src, int usec)
{
#ifdef GII_POLL_TIMEOUT
#else  /* GII_POLL_TIMEOUT */
	DPRINT_CORE("timeout events not implemented\n");
	return -1;
#endif /* GII_POLL_TIMEOUT */
}

int
giiPollOnHandle(struct gii_source *src,  int hdl)
{
#ifdef GII_POLL_HANDLE
#else  /* GII_POLL_HANDLE */
	DPRINT_CORE("handle events not implemented\n");
	return -1;
#endif /* GII_POLL_HANDLE */
}

int
giiCancelPoll(struct gii_source *src, int lnk)
{
	return -1;
}


/*
******************************************************************************
 User API
******************************************************************************
*/

gii_input_t
giiInput(void)
{
	struct gg_stem * stem;
	
	if((stem = ggNewStem(NULL)) == NULL)
		return NULL;
	
	if(ggAttachAPI(&_gii_api, stem) < 0) {
		ggDelStem(stem);
		return NULL;
	}
	
	return (gii_input_t)stem;
}

int
giiAddSource(gii_input_t stem, const char *input, ...) {
	
	struct gii_input * inp = GII_INPUT(stem);
	
	input = NULL;
	
	return 0;
}

int
giiDelSource(gii_input_t stem, uint32 target)
{
	struct gii_source *src;
	struct gii_input  *inp = GII_INPUT(stem);
	
	target &= GII_SOURCEMASK;
	
	FOREACH_SOURCE(src, inp)
		if (src->origin == target) {
			_giiCloseSource(src);
			REM_SOURCE(src, inp);
			free(src);
			/* XXX update the input */
			return GGI_OK;
		}
	
	return GGI_ENOTFOUND;
}



/*  This will be deprecated
 */
gii_input_t
giiOpen(const char *input)
{
	gii_input_t inp;
	
	DPRINT_MISC("giiOpen(\"%s\")\n", input);
	
	if ((inp = giiInput()) == NULL)
		return NULL;
	giiAddSource(inp, input);
	
	return inp;
}

int
giiClose(gii_input_t stem)
{
	struct gii_input  *inp = GII_INPUT(stem);
	
	DPRINT_MISC("giiClose(%p)\n", inp);
	
	_giiDetach(&_gii_api, stem);
	
	return GGI_OK;
}

int
giiJoinInputs(gii_input_t s1, gii_input_t s2)
{
	struct gii_input  *inp1  = GII_INPUT(s1);
	struct gii_input  *inp2 = GII_INPUT(s2);
	
	DPRINT_MISC("giiJoinInputs(%p, %p)\n", inp1, inp2);
	
	return NULL;
}

int
giiSplitInputs(gii_input_t s1, gii_input_t s2, uint32 origin, uint32 flags)
{
	struct gii_input  *inp1 = GII_INPUT(s1);
	struct gii_input  *inp2 = GII_INPUT(s2);
	
	DPRINT_MISC("giiSplitInputs(%p, %p, 0x%x, 0x%x)\n",
		    inp1, inp2, origin, flags);
	
	return GGI_ENOTFOUND;
}

int
giiEventsQueued(gii_input_t stem, gii_event_mask mask)
{
	int count = 0;
	int i;
	struct gii_input *inp = GII_INPUT(stem);
	
	DPRINT_EVENTS("giiEventsQueued(%p, 0x%x)\n", inp, mask);
	
	if (_gii_threadsafe)
		ggLock(inp->queue->mutex);
	
	mask &= inp->queue->seen;
	for (i = 0; mask; i++, mask >>= 1)
		if ((mask & 1))
			count += inp->queue->queues[i]->count;
	
	if (_gii_threadsafe)
		ggUnlock(inp->queue->mutex);
	
	return count;
}

int
giiEventRead(gii_input_t stem, gii_event *ev, gii_event_mask mask)
{
	struct gii_input  *inp = GII_INPUT(stem);
	
	DPRINT_EVENTS("giiEventRead(%p, %p, 0x%x)\n", inp, ev, mask);
	
	if (! (mask & inp->queue->seen))
		/* Block until an event comes in */
		giiEventPoll(inp, mask, NULL);
	
	return _giiEvQueueRelease(inp, ev, mask);
}

/*
 * ** Event Masks **
 */

int
giiSetEventMask(gii_input_t stem, gii_event_mask evm)
{
	struct gii_source *src;
	int rc = -1;
	int i;
	struct gii_input  *inp = GII_INPUT(stem);
	
	DPRINT_EVENTS("giiSetEventMask(%p, 0x%x)\n", inp, evm);
	
	FOREACH_SOURCE(src, inp)
		if(src->ops.setmask)
			src->ops.setmask(src, evm);
	
	/* Flush any events whose bit is 0 in the new mask.
	 * Is that really desireable ? Andy
	 */
	if (_gii_threadsafe)
		ggLock(inp->queue->mutex);
	
	for (i=0; i < evLast; i++)
		if (((evm & (1 << i)) == 0) && inp->queue->queues[i]) {
			inp->queue->queues[i]->head  = 0;
			inp->queue->queues[i]->tail  = 0;
			inp->queue->queues[i]->count = 0;
			inp->queue->seen&=~(1 << i);	/* Not seen ! */
		}
	
	if (_gii_threadsafe)
		ggUnlock(inp->queue->mutex);
	
	return rc;
}

gii_event_mask
giiGetEventMask(gii_input_t stem)
{
	struct gii_input  *inp = GII_INPUT(stem);
	
	DPRINT_EVENTS("giiGetEventMask(%p)\n", inp);
	
	return inp->eventmask;
}

int
giiEventSend(gii_input_t stem, gii_event *ev)
{
	struct gii_source *src;
	struct gii_input  *inp = GII_INPUT(stem);
	
	DPRINT_EVENTS("giiEventSend(%p, %p)\n", inp, ev);
	
	APP_ASSERT(inp != NULL, "giiEventSend: inp is NULL");
	
	_giiEvTimestamp(ev);
	
	/* FIXME! We should allow this to be or-ed in */
	ev->any.origin = GII_EV_ORIGIN_SENDEVENT;
	
	if (ev->any.target == GII_EV_TARGET_QUEUE)
		return _giiEvQueueAdd(inp, ev);
	
	if(ev->any.target == GII_EV_TARGET_ALL) {
		FOREACH_SOURCE(src, inp)
			if(src->ops.event)
				src->ops.event(src, ev);
	}
	else {
		FOREACH_SOURCE(src, inp)
			if(GII_SAMESOURCE(src->origin,ev->any.target))
				if(src->ops.event)
					return src->ops.event(src, ev);
	}
	
	return GGI_EEVNOTARGET;
}

void giiPanic(const char *format, ...)
{
	va_list ap;

	va_start(ap, format);
	vfprintf(stderr, format, ap);
	fflush(stderr);
	va_end(ap);

	while(giiExit() > 0);	/* kill all instances ! */
	exit(1);
}

int
giiQueryDeviceInfo(gii_input_t stem, uint32 origin,
		   gii_cmddata_getdevinfo *info)
{
	struct gii_device *dev;
	struct gii_input  *inp = GII_INPUT(stem);
	
	dev = _giiFindDevice(inp,origin);
	if (dev) {
		*info = *dev->devinfo;
		return 0;
	}
	return GGI_ENOMATCH;
}

int
giiQueryValInfo(gii_input_t stem,
		uint32 origin,
		uint32 valnumber,
		gii_cmddata_getvalinfo *info)
{
	struct gii_device *dev;
	struct gii_input  *inp = GII_INPUT(stem);
	
	dev = _giiFindDevice(inp,origin);
	if (dev) {
		if (valnumber >= dev->devinfo->num_axes)
			return GGI_ENOSPACE;
		*info = dev->valinfo[valnumber];
		return 0;
	}
	return GGI_ENOMATCH;
}



int
giiMTInit(void)
{
	_gii_threadsafe = 1;
	return 0;
}

int
giiInit(void)
{
	int err;
	const char * str;
	
	if ((err = ggInitAPI(NULL, &_gii_api))) {
		if(err < 0) {
			DPRINT("could not install API");
			return err;
		}
		return 0;
	}
	
	err = GGI_ENOMEM;
	
	if ((_gii_event_lock = ggLockCreate()) == NULL) {
		DPRINT_CORE("unable to initialize event mutex.\n");
		goto out_gg_exit;
	}
	
	if(ggLoadConfig(GIICONFFILE, &_gii_confhandle)) {
		DPRINT_CORE("fatal error - could not load %s\n", GIICONFFILE);
		goto out_destroy_event;
	}
	
	str = getenv("GGI_DEBUGSYNC");
	if (str != NULL) {
		_giiDebug |= DEBUG_SYNC;
	}
	
	str = getenv("GII_DEBUG");
	if (str != NULL) {
		_giiDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("%s Debugging=%d\n",
			    DEBUG_ISSYNC ? "sync" : "async",
			    _giiDebug);
	}
	
	_giiInitBuiltins();
	
	return 0;
	
out_destroy_event:
	ggLockDestroy(_gii_event_lock);
out_gg_exit:
	ggExitAPI(&_gii_api);
	return err;
}

int giiExit(void)
{
	int ret;
	
	DPRINT_CORE("giiExit() called\n");
	
	if((ret = ggExitAPI(&_gii_api)))
		return ret;
	
	DPRINT_CORE("giiExit: really destroying.\n");
	
	_giiExitBuiltins();
	
	ggFreeConfig(_gii_confhandle);
	ggLockDestroy(_gii_event_lock);
	ggExit();
	
	DPRINT_CORE("giiExit: done!\n");
	
	return 0;
}
