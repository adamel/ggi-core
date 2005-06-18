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

#include <ggi/gii-module.h>
#include <ggi/gii.h>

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
**  Exported variables
******************************************************************************
*/

uint32 _giiDebug;

/*
******************************************************************************
**  Static variables
******************************************************************************
*/

static uint32   _origins          = GII_MAXDEVICES;
static int      _gii_threadsafe   = 0;
static void    *_gii_confhandle	  = NULL;

static int  _giiInit(struct gg_api *);
static void _giiExit(struct gg_api *);
static int  _giiAttach(struct gg_api *, struct gg_stem *);
static int  _giiDetach(struct gg_api *, struct gg_stem *);

static struct gg_api _gii_api = GG_API_INITIALIZER(
	"gii",
	GG_API_VERSION(3,0,0,0),
	sizeof(struct gii_input),
	GG_API_OPS(_giiInit,_giiExit,_giiAttach,_giiDetach,NULL)
	);
	
#define GII_INPUT(stem) STEM_API_DATA(stem,(&_gii_api),struct gii_input*)

/*
******************************************************************************
**  Internal helpers
******************************************************************************
*/

/* Make event timestamps strictly monotonic.
 */
static inline void
_giiEvTimestamp(gii_event *ev)
{
	static struct timeval last_event = { 0, 0 };
	
	ggCurTime(&(ev->any.time));
	if((ev->any.time.tv_sec > last_event.tv_sec)
	   || ((ev->any.time.tv_sec == last_event.tv_sec)
	       && (ev->any.time.tv_usec > last_event.tv_usec)))
		last_event = ev->any.time;
	else {
		if(++last_event.tv_usec >= 1000000) {
			last_event.tv_usec -= 1000000;
			++last_event.tv_sec;
		}
		ev->any.time = last_event;
	}
}

/*
******************************************************************************
**  EvQueue mechanisms
******************************************************************************
*/

/* Allocate an event queue
 */
static struct gii_ev_queue *
_giiEvQueueSetup(void)
{
	struct gii_ev_queue *qp;
	
	DPRINT_CORE("_giiEvQueueSetup()\n");
	
	if ((qp = calloc(1,sizeof(*qp))) == NULL)
		return NULL;
	
	DPRINT_CORE("- alloc %p\n", qp);
	
	return qp;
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
	
	DPRINT_EVENTS("_giiEvQueueAdd(%p, %p)\n", inp, ev);
	
	/* Check if type is in range */
	if (ev->any.type >= evLast) {
		DPRINT_EVENTS("! bad event type: 0x%x\n", ev->any.type );
		return 0;
	}
	
	/* Tell all the filters */
	FOREACH_SOURCE(src, inp)
		if (src->ops.filter)
			/*  the source is not allowed to close the input
			 *  during the callback, but that should never append
			 *  anyway.
			 */
			if (src->ops.filter(src, ev))
				/* Event eaten by filter */
				return 0;
	
	if (_gii_threadsafe)
		ggLock(inp->queue.mutex);
	
	if (inp->queue.queues[ev->any.type])
		qp = inp->queue.queues[ev->any.type];
	else {
		qp = _giiEvQueueSetup();
		if (qp == NULL) {
			if (_gii_threadsafe) ggUnlock(inp->queue.mutex);
			return GGI_ENOMEM;
		}
		inp->queue.queues[ev->any.type] = qp;
	}
	
	DPRINT_EVENTS("- adding event type %d, size %d at pos %d\n",
		      ev->any.type, ev->size, qp->count);
	
	ret = _giiAddEvent(qp, ev);
	if (ret != 0) {
		if (_gii_threadsafe)
			ggUnlock(inp->queue.mutex);
		return ret;
	}
	
	inp->queue.seen |= (1 << ev->any.type);
	
	if (_gii_threadsafe) {
		/* Notify any other threads which may be blocking on
		   this input */
		/* _giiAsyncNotify(inp); */
		ggUnlock(inp->queue.mutex);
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
	
	DPRINT_EVENTS("_giiEvQueueRelease(%p, %p, 0x%x)\n",
		      inp, ev, mask);
	
	if (_gii_threadsafe)
		ggLock(inp->queue.mutex);
	
	evm = mask & inp->queue.seen;
	
	/* Got nothing.. */
	if (evm == 0) {
		if (_gii_threadsafe)
			ggUnlock(inp->queue.mutex);
		return 0;
	}
	
	/* Max timestamp.. */
	t_min.tv_sec  = 0x7FFFFFFF;
	t_min.tv_usec = 0x7FFFFFFF;
	
	/* Get the specified event out of the queue.  If the user asks
	 * for more than one event type, return the one that has been
	 * waiting the longest.
	 */
	for (queue=0; queue < evLast; queue++) {
		struct gii_ev_queue *qp_tmp;
		
		DPRINT2_EVENTS("- queue = %p, queue->queues = %p, "
			       "queue->queues[queue] = %p\n",
			       inp->queue, inp->queue.queues,
			       inp->queue.queues[queue]);
		qp_tmp = inp->queue.queues[queue];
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
				DPRINT2_EVENTS("- plausible found.\n");
				qp = qp_tmp;
				t_min = t_tmp;
			}
		}
	}
	
	/* Shouldn't happen.. */
	LIB_ASSERT(qp != NULL, "! Arrgghh!! Nothing plausible");
	if (qp == NULL) {
		if (_gii_threadsafe)
			ggUnlock(inp->queue.mutex);
		return 0;
	}
	
	_giiGetEvent(qp, ev);
	
	if (qp->count == 0) {
		inp->queue.seen &= ~(1 << ev->any.type);
	}
	
	if (_gii_threadsafe)
		ggUnlock(inp->queue.mutex);
	
	DPRINT_EVENTS("- retrieved event type %d, size %d.\n", 
		      ev->any.type, ev->size);
	
	return ev->size;
}

/*
******************************************************************************
**  Internal source operations
******************************************************************************
*/

/* Default devinfo sender
 * Most input targets implement the devinfo sender in this way.
 * It is static, and will be set by default on the source,
 * If the source wants to chaneg it but also needs the default
 * as fall back, it must keep a reference to it.
 */
static int
_giiStdSendDevInfo(struct gii_source *src, gii_cmddata_getdevinfo *data)
{
	gii_event ev;
	gii_cmddata_getdevinfo *dinfo;
	int size;
	
	size = sizeof(gii_cmd_nodata_event) + sizeof(gii_cmddata_getdevinfo);
	
	DPRINT_EVENTS("_giiStdSendDevInfo(%p, %p\n)", src, data);
	
	giiEventBlank(&ev, size);
	
	ev.any.size	= size;
	ev.any.type	= evCommand;
	ev.any.origin	= src->origin;
	ev.cmd.code	= GII_CMDCODE_GETDEVINFO;
	
	dinfo = (gii_cmddata_getdevinfo *) ev.cmd.data;
	*dinfo = *data;
	
	return _giiEvQueueAdd(src->impl.inp, &ev);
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
	
	DPRINT_EVENTS("_giiStdSendValEvent(%p, %p, %i, %i)\n",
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
	
	return _giiEvQueueAdd(src->impl.inp, &ev);
}


static void 
_giiCloseSource(struct gii_source *src)
{
	struct gii_device * dev;
	
	DPRINT_CORE("_giiCloseSource(%p)\n",src);
	
	/* free all devices */
	while((dev = FIRST_DEVICE(src))) {
		REM_DEVICE(dev, src);
		free(dev);
	}
	
	/* remove all nerves */
	_giiCutAllNerves(src);
	
	/* forbid further registration on this source */
	src->flags |= GII_SRCFLAG_CLOSING;
	
	if(src->ops.close)
		src->ops.close(src);
	
	/* release the module */
	if (src->impl.scope)
		ggDelScope(src->impl.scope);
}

/*
******************************************************************************
**  Internal input operations
******************************************************************************
*/

/* Prepare the queue for that input. Individual queues are created on demand.
 */
static int
_giiEvQueueInstall(struct gii_input *inp)
{
	DPRINT_CORE("_giiEvQueueInstall(%p)\n", inp);
	
	if ((inp->queue.mutex = ggLockCreate()) == NULL)
		return GGI_EUNKNOWN;
	
	return GGI_OK;
}

/* Destroy the queue for that input. Set pointer to NULL to catch late calls.
 */
static void
_giiEvQueueDestroy(struct gii_input *inp)
{
	int queue;
	
	DPRINT_CORE("_giiEvQueueDestroy(%p)\n", inp);
	
	DPRINT2_CORE("- destroying %p, %p\n", &inp->queue, inp->queue.queues);
	
	for (queue = 0; queue < evLast; queue++)
		if (inp->queue.queues[queue])
			free(inp->queue.queues[queue]);
	
	if (inp->queue.mutex)
		ggLockDestroy(inp->queue.mutex);
	
	DPRINT_CORE("_giiEvQueueDestroy done\n");
}

/* Allocate memory for an input descriptor and initialize it.
 * It also allocates an event queue.
 */
static int
_giiAttach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp;
	int err;
	
	inp = GII_INPUT(stem);
	
	if ((err = _giiEvQueueInstall(inp)) != 0)
		return err;
	
	if ((err = _giiReactorInstall(inp)) != 0) {
		_giiEvQueueDestroy(inp);
		return err;
	}
	
	if (_gii_threadsafe)
		inp->mutex = ggLockCreate();
	
	GG_LIST_INIT(&inp->sources);
	
	return GGI_OK;
	/* gcc warning */
	api = NULL;
}

/* Frees an input
 */
static int
_giiDetach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp;
	
	inp = GII_INPUT(stem);
	
	_giiReactorDestroy(inp);
	
	_giiEvQueueDestroy(inp);
	
	/* Free the associated device info structures */
	giiClose(stem, GII_EV_TARGET_ALL);
	
	if (inp->mutex) 
		ggLockDestroy(inp->mutex);
	
	return GGI_OK;
	/* gcc warning */
	api = NULL;
}

/* Find a device by its origin
 */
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

/*
******************************************************************************
**  Module API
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
	
	DPRINT("giiAddDevice(%p, %p, %p)\n",src, devinfo, valinfo);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("- source is being closed.");
		return 0;
	}
	
	if((src->origin & GII_DEVICEMASK) == GII_DEVICEMASK ) {
		DPRINT_CORE("! origin overflowed.");
		return 0;
	}
	
	if((dev = calloc(1, sizeof(*dev))) == NULL) {
		DPRINT_CORE("! mem error.");
		return 0;
	}
	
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
	
	DPRINT("giiDelDevice(%p, 0x%x)\n", src, origin);
	
	FOREACH_DEVICE(dev, src)
		if (dev->origin == origin) {
			REM_DEVICE(dev, src);
			free(dev);
			/* XXX update the input mask? */
			return GGI_OK;
		}
	
	return GGI_ENOTFOUND;
}

int
giiPushEvent(struct gii_source *src, gii_event *ev)
{
	DPRINT_EVENTS("giiPushEvent(%p, %p)\n", src, ev);
	
	return _giiEvQueueAdd(src->impl.inp, ev);
}

int
giiWatchFD(struct gii_source *src, gii_nerve* nrv, int fd, int mode)
{
	
	DPRINT_MISC("giiWatchFD(%p, %p, %i, %i)\n",src,nrv,fd,mode);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is being closed.");
		return GGI_EBUSY;
	}
	if (!src->impl.inp->reactop->fd) {
		DPRINT_CORE("! fds not supported.");
		return GGI_ENOFUNC;
	}
	return src->impl.inp->reactop->fd(src, nrv, fd, mode);
}

int
giiWatchTimer(struct gii_source *src, gii_nerve* nrv, unsigned int msec)
{
	
	DPRINT_MISC("giiWatchTimer(%p, %p, %u)\n",src,nrv,msec);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is being closed.");
		return GGI_EBUSY;
	}
	if (!src->impl.inp->reactop->timer) {
		DPRINT_CORE("! timers not supported.");
		return GGI_ENOFUNC;
	}
	return src->impl.inp->reactop->timer(src, nrv, msec);
}

int
giiWatchSignal(struct gii_source * src, gii_nerve* nrv, int sig)
{
	
	DPRINT_MISC("giiWatchSignal(%p, %p, %i)\n",src,nrv,sig);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is being closed.");
		return GGI_EBUSY;
	}
	if (!src->impl.inp->reactop->signal) {
		DPRINT_CORE("! signals not supported.");
		return GGI_ENOFUNC;
	}
	return src->impl.inp->reactop->signal(src, nrv, sig);
}

int
giiWatchHandle(struct gii_source *src, gii_nerve *nrv, HANDLE hndl)
{
	
	DPRINT_MISC("giiWatchSignal(%p, %p, 0x%x)\n",src,nrv,hndl);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is being closed.");
		return GGI_EBUSY;
	}
	if (!src->impl.inp->reactop->handle) {
		DPRINT_CORE("! handles not supported.");
		return GGI_ENOFUNC;
	}
	return src->impl.inp->reactop->handle(src, nrv, hndl);
}

int
giiCutNerve(struct gii_source *src, gii_nerve *nrv)
{
	
	DPRINT_MISC("giiCutNerve(%p, %p)\n",src,nrv);
	
	return src->impl.inp->reactop->cancel(src, nrv);
}

/*
******************************************************************************
** User API
******************************************************************************
*/

int
giiAttach(struct gg_stem *stem)
{
	DPRINT_CORE("giiAttach(%p)\n", stem);
	
	return ggAttachAPI(&_gii_api, stem);
}

int
giiDetach(struct gg_stem *stem)
{
	DPRINT_CORE("giiDetach(%p)\n", stem);
	
	return ggDetachAPI(&_gii_api, stem);
}

gii_input
giiInput(void)
{
	struct gg_stem * stem;
	
	DPRINT_CORE("giiInput()\n");
	
	if((stem = ggNewStem(NULL)) == NULL)
		return NULL;
	
	if(giiAttach(stem) < 0) {
		ggDelStem(stem);
		return NULL;
	}
	
	return (gii_input)stem;
}

static int
_giiAddSource(struct gii_input *inp,
	      gg_scope scope,
	      giifunc_src_init *init,
	      const char *target,
	      const char *options,
	      void * argptr)
{
	struct gii_source *src;
	
	if((src = calloc(1, sizeof(*src))) == NULL) {
		DPRINT_CORE("! calloc failed\n");
		return GGI_ENOMEM;
	}
	src->impl.inp = inp;
	src->origin = _origins;
	
	_origins += GII_MAXDEVICES;
	
	ADD_SOURCE(src, inp);
	
	if(init(src, target, options, argptr) < 0) {
		/* if init failed, close must not be called */
		DPRINT_CORE("! init failed\n");
		src->ops.close = NULL;
		_giiCloseSource(src);
		REM_SOURCE(src, inp);
		free(src);
		return GGI_EUNKNOWN;
	}
	
	DPRINT_CORE("- source attached: \"%s:%s\",%p -> origin 0x%x\n",
		    target, options, argptr, src->origin);
	
	src->impl.scope = scope;
	return GGI_OK;
}

int
giiOpen(gii_input stem, const char *input, void *argptr)
{
	struct gii_input * inp;
	
	DPRINT_CORE("giiOpen(%p, \"%s\", %p)\n", stem, input, argptr);
	
	inp = GII_INPUT(stem);
	
	if(input == NULL)
		if((input = getenv("GII_INPUT")) == NULL)
			input = "input-default";
	
	return ggOpenTarget(input, _gii_confhandle, "GIIdlinit",
			    (ggfunc_target_open*)_giiAddSource,inp,argptr,0);
}

int
giiClose(gii_input stem, uint32 target)
{
	struct gii_source *src;
	struct gii_input  *inp;
	
	DPRINT_CORE("giiClose(%p, 0x%x)\n", stem, target);
	
	inp = GII_INPUT(stem);
	
	if(target == GII_EV_TARGET_ALL) {
		while((src = FIRST_SOURCE(inp))) {
			_giiCloseSource(src);
			REM_SOURCE(src, inp);
			free(src);
		}
		inp->eventmask = emNothing;
		return GGI_OK;
	}
	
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

int
giiTransfer(gii_input s1, gii_input s2, uint32 target)
{
	struct gii_input  *inp1, *inp2;
	
	DPRINT_MISC("giiTransfer(%p, %p, 0x%x)\n", s1, s2, target);
	
	inp1 = GII_INPUT(s1);
	inp2 = GII_INPUT(s2);
	
	return GGI_ENOFUNC;
}

int
giiEventsQueued(gii_input stem, gii_event_mask mask)
{
	int count = 0;
	int i;
	struct gii_input *inp;
	
	DPRINT_EVENTS("giiEventsQueued(%p, 0x%x)\n", stem, mask);
	
	inp = GII_INPUT(stem);
	
	if (_gii_threadsafe)
		ggLock(inp->queue.mutex);
	
	mask &= inp->queue.seen;
	for (i = 0; mask; i++, mask >>= 1)
		if ((mask & 1))
			count += inp->queue.queues[i]->count;
	
	if (_gii_threadsafe)
		ggUnlock(inp->queue.mutex);
	
	return count;
}

gii_event_mask
giiEventPoll(gii_input stem, gii_event_mask mask, struct timeval *timeout)
{
	struct gii_input  *inp;
	gii_event_mask tmpmask;
	
	DPRINT_EVENTS("giiEventPoll(%p, 0x%x, %p)\n", stem, mask, timeout);
	
	inp = GII_INPUT(stem);
	
	do {
		if ((tmpmask = (mask & inp->queue.seen)))
			break;
	} while(inp->reactop->poll(inp, timeout) > 0);
	
	return tmpmask;
}

int
giiEventRead(gii_input stem, gii_event *ev, gii_event_mask mask)
{
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiEventRead(%p, %p, 0x%x)\n", stem, ev, mask);
	
	inp = GII_INPUT(stem);
	
	if (! (mask & inp->queue.seen))
		/* Block until an event comes in */
		giiEventPoll(stem, mask, NULL);
	
	return _giiEvQueueRelease(inp, ev, mask);
}

int
giiSetEventMask(gii_input stem, gii_event_mask evm)
{
	struct gii_source *src;
	int rc = -1;
	int i;
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiSetEventMask(%p, 0x%x)\n", stem, evm);
	
	inp = GII_INPUT(stem);
	
	FOREACH_SOURCE(src, inp)
		if(src->ops.setmask)
			/*  This might result in devices to be
			 *  closed or brought back, as well as
			 *  lowlevel event (un)registrations.
			 */
			src->ops.setmask(src, evm);
	
	/* Flush any events whose bit is 0 in the new mask.
	 * Is that really desireable ? Andy
	 */
	if (_gii_threadsafe)
		ggLock(inp->queue.mutex);
	
	for (i=0; i < evLast; i++)
		if (((evm & (1 << i)) == 0) && inp->queue.queues[i]) {
			inp->queue.queues[i]->head  = 0;
			inp->queue.queues[i]->tail  = 0;
			inp->queue.queues[i]->count = 0;
			inp->queue.seen&=~(1 << i);	/* Not seen ! */
		}
	
	if (_gii_threadsafe)
		ggUnlock(inp->queue.mutex);
	
	return rc;
}

gii_event_mask
giiGetEventMask(gii_input stem)
{
	struct gii_input *inp;
	
	DPRINT_EVENTS("giiGetEventMask(%p)\n", stem);
	
	inp = GII_INPUT(stem);
	
	return inp->eventmask;
}

int
giiEventSend(gii_input stem, gii_event *ev)
{
	struct gii_source *src;
	struct gii_input *inp;

	DPRINT_EVENTS("giiEventSend(%p, %p)\n", stem, ev);
	
	inp = GII_INPUT(stem);
	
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
	else
		FOREACH_SOURCE(src, inp)
			if(GII_SAMESOURCE(src->origin,ev->any.target))
				if(src->ops.event)
					return src->ops.event(src, ev);
	
	return GGI_EEVNOTARGET;
}

void
giiPanic(const char *format, ...)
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
giiQueryDeviceInfo(gii_input stem, uint32 origin,
		   gii_cmddata_getdevinfo *info)
{
	struct gii_device *dev;
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiQueryDeviceInfo(%p, 0x%x, %p)\n",stem,origin,info);
	
	inp = GII_INPUT(stem);
	
	dev = _giiFindDevice(inp, origin);
	if (dev) {
		*info = *dev->devinfo;
		return 0;
	}
	return GGI_ENOMATCH;
}

int
giiQueryValInfo(gii_input stem,
		uint32 origin,
		uint32 valnumber,
		gii_cmddata_getvalinfo *info)
{
	struct gii_device *dev;
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiQueryValInfo(%p, 0x%x, %i, %p)\n",
		      stem,origin,valnumber,info);
	
	inp = GII_INPUT(stem);
	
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
	DPRINT_CORE("giiMTInit()\n");
	
	_gii_threadsafe = 1;
	return 0;
}

static int
_giiInit(struct gg_api* api)
{
	const char * str;
	
	if(ggLoadConfig(GIICONFFILE, &_gii_confhandle)) {
		DPRINT_CORE("! fatal error - could not load %s\n", GIICONFFILE);
		return GGI_ENOFILE;
	}
	
	str = getenv("GGI_DEBUGSYNC");
	if (str != NULL)
		_giiDebug |= DEBUG_SYNC;
	
	str = getenv("GII_DEBUG");
	if (str != NULL) {
		_giiDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("- %s debugging=%d\n",
			    DEBUG_ISSYNC ? "sync":"async",
			    _giiDebug);
	}
	
	_giiInitBuiltins();
	
	return GGI_OK;
}


static void
_giiExit(struct gg_api* api)
{
	DPRINT_CORE("- really destroying.\n");
	
	_giiExitBuiltins();
	
	ggFreeConfig(_gii_confhandle);
	
	DPRINT_CORE("- done!\n");
	
	/* gcc warning */
	api = NULL;
}

int
giiInit(void)
{
	DPRINT_CORE("giiInit()\n");
	
	return ggInitAPI(NULL, &_gii_api);
}

int
giiExit(void)
{
	DPRINT_CORE("giiExit()\n");
	
	return ggExitAPI(&_gii_api);
}


void
giiPrintInput(gii_input stem) {
	struct gii_input  *inp;
	struct gii_source *src;
	
	inp = GII_INPUT(stem);
	
	printf("--------------------\n");
	printf("input %p\n", (void*)inp);
	
	FOREACH_SOURCE(src, inp) {
		printf("- source %p: origin 0x%x.\n", (void*)src, src->origin);
	}
	
	printf("--------------------\n");
	
}
