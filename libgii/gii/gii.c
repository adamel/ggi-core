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

uint32_t _giiDebug;

/*
******************************************************************************
**  Static variables
******************************************************************************
*/

static struct gii_reactor * reactor = NULL;

static uint32_t _origins          = GII_MAXDEVICES; /* next available */
static int      _gii_threadsafe   = 0; /* XXX always 0 for now. */
static void    *_gii_confhandle	  = NULL;

static struct gg_publisher pub_src_change;

static int  _giiInit(struct gg_api *);
static void _giiExit(struct gg_api *);
static int  _giiAttach(struct gg_api *, struct gg_stem *);
static void _giiDetach(struct gg_api *, struct gg_stem *);
static void _giiDumpInput(struct gg_api *, struct gg_stem *);
static struct gg_publisher* _giiGetPublisher(struct gg_api *, struct gg_stem *, int);

static struct gg_api _gii_api = GG_API_INITIALIZER(
	"gii",
	GG_API_VERSION(3,0,0,0),
	GG_API_OPS(_giiInit,_giiExit,
		   _giiAttach,_giiDetach,
		   _giiGetPublisher,
		   _giiDumpInput)
	);

#define GII_INPUT(stem) STEM_API_DATA(stem,(&_gii_api),struct gii_input*)
#define GII_PRIV(stem) STEM_API_PRIV(stem,(&_gii_api))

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

/* Add event to a queue
 */
static inline int
_giiAddEvent(struct gii_ev_queue *qp, gii_event *ev)
{
	if (qp->head < qp->tail) {
		if ((unsigned)(qp->tail - qp->head - 1) < ev->size) {
			DPRINT_EVENTS("! event queue overflow\n");
			return GGI_EEVOVERFLOW;
		}
	} else if (qp->head > qp->tail) {
		if ((qp->head + ev->size) > GII_Q_THRESHOLD) {
			/* Event crosses threshold, thus we need space
			   at start of buffer to put head (tail may be
			   at 0, but head == tail means an empty buffer).
			*/
			if (qp->tail == 0) {
				DPRINT_EVENTS("! event queue overflow\n");
				return GGI_EEVOVERFLOW;
			}
		}
	}
	
	/* Add the event, and mark that we've seen it.. */
	memcpy(qp->buf + qp->head, ev, ev->size);
	
	qp->count++;
	qp->head += ev->size;
	
	if (qp->head > GII_Q_THRESHOLD)
		qp->head = 0;
	
	return GGI_OK;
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
	uint8_t size = qp->buf[qp->tail];
	
	/* Pull event out of queue.. */
	memcpy(ev, qp->buf + qp->tail, size);
	
	qp->count--;
	qp->tail += size;
	
	if (qp->tail > GII_Q_THRESHOLD) {
		qp->tail = 0;
	}
}

/* Put an event on an input.
 */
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
		return GGI_EARGINVAL;
	}
	
	/* Tell all the filters */
	input_FOREACH_SOURCE(inp, src)
		if (src->ops.filter)
			/*  the source is not allowed to close the input
			 *  during the callback, but that should never append
			 *  anyway.
			 */
			if (src->ops.filter(src, ev)) {
				/* Event eaten by filter */
				DPRINT_EVENTS("- event blocked by filter %p",
					      src);
				return GGI_OK;
			}
	
	if (_gii_threadsafe)
		ggLock(inp->queue.mutex);
	
	if (inp->queue.queues[ev->any.type])
		qp = inp->queue.queues[ev->any.type];
	else {
		if ((qp = calloc(1, sizeof(*qp))) == NULL) {
			DPRINT_EVENTS("! cannot allocate event queue.\n");
			if (_gii_threadsafe)
				ggUnlock(inp->queue.mutex);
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
	
	return GGI_OK;
}

/* Release an event from the queue set. Select the earliest one.
 * Returns event-size. 0 = fail.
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
	
	DPRINT_EVENTS("_giiEvQueueRelease(%p, %p, 0x%x)\n", inp, ev, mask);
	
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
			uint8_t *e_tmp = (uint8_t *)_giiPeekEvent(qp_tmp);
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
	
	if (qp->count == 0)
		inp->queue.seen &= ~(1 << ev->any.type);
	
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
 * If the source wants to change it but also needs the default
 * as fall back, it must keep a reference to it.
 */
static int
_giiSendDevInfo(struct gii_source *src, struct gii_device *dev)
{
	gii_event ev;
	struct gii_cmddata_devinfo *dinfo;
	
#define EVSIZE sizeof(gii_cmd_nodata_event)+sizeof(struct gii_cmddata_devinfo)
	giiEventBlank(&ev, EVSIZE);
	
	ev.any.size	= EVSIZE;
	ev.any.type	= evCommand;
	ev.any.origin	= dev->origin;
	ev.cmd.code	= GII_CMDCODE_DEVICE_INFO;
	
	dinfo = (struct gii_cmddata_devinfo *) ev.cmd.data;
	*dinfo = *dev->devinfo;
#undef EVSIZE	
	return _giiEvQueueAdd(src->impl.inp, &ev);
}

/* Default valuator sender
 * Most input targets implement the valuator sender in this way.
 */
static int
_giiStdSendValEvent(struct gii_source *src,
		    struct gii_cmddata_valinfo *vi,
		    int val,
		    int maxval)
{
	struct gii_cmddata_valinfo *VI = NULL;
	gii_event ev;
	size_t size;
	
	DPRINT_EVENTS("_giiStdSendValEvent(%p, %p, %i, %i)\n",
		      src, VI, val, maxval);
	
	if (val >= maxval) return GGI_EARGINVAL;
	
	size = sizeof(gii_cmd_nodata_event)+sizeof(struct gii_cmddata_valinfo);
	
	giiEventBlank(&ev, size);
	
	ev.any.size	= size;
	ev.any.type	= evCommand;
	ev.any.origin	= src->origin;
	ev.cmd.code	= GII_CMDCODE_VALUATOR_INFO;
	
	VI = (struct gii_cmddata_valinfo *) ev.cmd.data;
	
	*VI = vi[val];
	
	return _giiEvQueueAdd(src->impl.inp, &ev);
}

/* required by the reactor */
void 
_giiCloseSource(struct gii_source *src)
{
	struct gii_device * dev;
	gii_cmd_nodata_event ev;
	
	DPRINT_CORE("_giiCloseSource(%p)\n",src);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is aleardy being closed.\n");
		return;
	}
	
	/* forbid further registration on this source */
	src->flags |= GII_SRCFLAG_CLOSING;
	
	/* notify the observers */
	ggNotifyObservers(&pub_src_change, GII_PUBLISH_SOURCE_CLOSED, src);
	ggNotifyObservers(&src->impl.inp->pub_src_change, GII_PUBLISH_SOURCE_CLOSED, src);
	
	ggClearPublisher(&src->impl.inp->pub_src_change);
	
	/* free all devices */
	while((dev = source_FIRST_DEVICE(src))) {
		if(!(src->flags & GII_SRCFLAG_OPENING)) {
			giiEventBlank((gii_event*)&ev, sizeof(ev));
			ev.origin = dev->origin;
			ev.type   = evCommand;
			ev.code   = GII_CMDCODE_DEVICE_CLOSE;
			giiPostEvent(src, (gii_event*)&ev);
		}
		source_REM_DEVICE(src, dev);
		free(dev);
	}
	
	reactor->unbind(src);
	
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

/*
 *  XXX possible improvement
 *
 *  It is not sure that the canmask is really useful.  We might want
 *  to drop this feature. In this adding and removing devices would be
 *  more direct.
 */
static inline void _updateMask(struct gii_input *inp) {
	struct gii_source *src;
	inp->canmask = emNothing;
	input_FOREACH_SOURCE(inp, src)
		inp->canmask |= src->mask;
}

/* Allocate memory for an input descriptor and initialize it.
 * It also allocates an event queue.
 */
static int
_giiAttach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp;
	int err;
	
	
	if((inp = calloc(1, sizeof(struct gii_input))) == NULL) {
		DPRINT_CORE("! could not allocate input struct.\n");
		return GGI_ENOMEM;
	}
	
	GII_PRIV(stem) = inp;
	
	input_INIT_SOURCES(inp);
	
	INIT_PUBLISHER(&(inp->pub_src_change));
	
	if ((inp->queue.mutex = ggLockCreate()) == NULL) {
		DPRINT_CORE("! could not create input queue mutex.\n");
		return GGI_EUNKNOWN;
	}
	
	if ((err = reactor->init(inp)) != GGI_OK) {
		DPRINT_CORE("! could not install reactor on input.\n");
		if (inp->queue.mutex)
			ggLockDestroy(inp->queue.mutex);
		return err;
	}
	
	/* By default, we listen to all events */
	inp->canmask = emNothing;
	inp->setmask = emAll;
	
	if (_gii_threadsafe)
		inp->mutex = ggLockCreate();
	
	return GGI_OK;
	/* gcc warning */
	api = NULL;
}

/* Frees an input
 */
static void
_giiDetach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp;
	int queue;
	
	inp = GII_INPUT(stem);
	
	/* close all sources */
	giiClose(stem, GII_EV_TARGET_ALL);
	
	/* destroy all queues */
	for (queue = 0; queue < evLast; queue++)
		if (inp->queue.queues[queue])
			free(inp->queue.queues[queue]);
	
	/* destroy queue lock */
	if (inp->queue.mutex)
		ggLockDestroy(inp->queue.mutex);
	
	/* destroy reactor */
	reactor->exit(inp);
	
	/* destroy input lock */
	if (inp->mutex) 
		ggLockDestroy(inp->mutex);
	
	free(inp);
	
	/* gcc warning */
	api = NULL;
}

/* Find a device by its origin
 */
static struct gii_device *
_giiFindDevice(struct gii_input *inp, uint32_t origin)
{
	struct gii_source *src;
	struct gii_device *dev;
	
	input_FOREACH_SOURCE(inp, src) {
		if (GII_IS_SAME_SOURCE(src->origin,origin)) {
			source_FOREACH_DEVICE(src, dev)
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

/* Add a new device to an input source and return its origin, or 0 on error.
 */
uint32_t
giiAddDevice(struct gii_source *src,
	     struct gii_cmddata_devinfo *devinfo,
	     struct gii_cmddata_valinfo *valinfo)
{
	struct gii_device *dev;
		
	DPRINT("giiAddDevice(%p, %p, %p)\n",src, devinfo, valinfo);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("- source is being closed.");
		return 0;
	}
	
	if((src->impl.next_origin & GII_DEVICEMASK) == GII_DEVICEMASK ) {
		DPRINT_CORE("! origin overflowed.");
		return 0;
	}
	
	if((dev = calloc(1, sizeof(*dev))) == NULL) {
		DPRINT_CORE("! mem error.");
		return 0;
	}
	
	dev->devinfo = devinfo;
	dev->valinfo = valinfo;
	dev->origin = ++src->impl.next_origin;
	
	source_ADD_DEVICE(src, dev);
	
	src->mask |= devinfo->can_generate;
	src->impl.inp->canmask |= src->mask;
	
	/*  If the device was added during the source initialization,
	 *  we do not want to send the device info right now in case
	 *  initialisation fails later. Instead, we wait for
	 *  initialization completion to send all device at once.
	 */
	if(!(src->flags & GII_SRCFLAG_OPENING))
		_giiSendDevInfo(src, dev);
	
	
	return dev->origin;
}

/*
 * Remove a device given by its origin.
 * 
 * return GGI_OK, or GGI_ENOTFOUND if no device match the origin.
 */
int
giiDelDevice(struct gii_source *src, uint32_t origin)
{
	struct gii_device *dev, *tmp;
	gii_cmd_nodata_event ev;
	
	gii_event_mask mask;
	
	DPRINT("giiDelDevice(%p, 0x%x)\n", src, origin);
	
	tmp = NULL;
	mask = emNothing;
	
	source_FOREACH_DEVICE(src, dev)
		if (dev->origin == origin)
			tmp = dev;
		else
			mask |= dev->devinfo->can_generate;
	
	if (tmp == NULL) {
		return GGI_ENOTFOUND;
	}
	
	/*  Report if removed outside of the source initialization. */
	if(!(src->flags & GII_SRCFLAG_OPENING)) {
		giiEventBlank((gii_event*)&ev, sizeof(ev));
		ev.origin = tmp->origin;
		ev.type   = evCommand;
		ev.code   = GII_CMDCODE_DEVICE_CLOSE;
		giiPostEvent(src, (gii_event*)&ev);
	}
	
	source_REM_DEVICE(src, tmp);
	free(tmp);
	
	if(src->mask != mask) {
		src->mask = mask;
		_updateMask(src->impl.inp);
	}
	
	return GGI_OK;
	
}

int
giiPostEvent(struct gii_source *src, gii_event *ev)
{
	DPRINT_EVENTS("giiPostEvent(%p, %p)\n", src, ev);
	
	/* block event if not in the current event mask */
	if(!(src->impl.inp->setmask & (1 << ev->any.type))) {
		DPRINT_EVENTS("! blocking event type=%i origin=0x%08x\n",
			     ev->any.type, ev->any.origin);
		return GGI_EARGINVAL;
	}
	
	return _giiEvQueueAdd(src->impl.inp, ev);
}

int
giiSetNerve(struct gii_source *src, union gii_nerve *nrv)
{
	DPRINT_MISC("giiSetNerve(%p, %p)\n",src,nrv);
	
	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is being closed.");
		return GGI_EBUSY;
	}
	
	if(nrv->any.type >= GII_NERVE_LAST) {
		DPRINT_CORE("! invalid nerve type %i.", nrv->any.type);
		return GGI_EARGINVAL;
	}
	
	return reactor->set_nerve(src, nrv);
}

int
giiCutNerve(struct gii_source *src, uint32_t *nrv)
{
	
	DPRINT_MISC("giiCutNerve(%p, %p)\n",src,nrv);
	
	return reactor->cut_nerve(src, nrv);
}

static int
_giiAddSource(struct gii_input *, gg_scope, giifunc_src_init*,
	      const char *, const char *, void *);

int
giiAddSource(struct gii_source *src, const char * input, void *argptr)
{
	return ggOpenTarget(input, _gii_confhandle, "GIIdlinit",
			    (ggfunc_target_open*)_giiAddSource,
			    src->impl.inp,argptr,0);
}

/*
******************************************************************************
** User API
******************************************************************************
*/

const char *
giiGetConfDir(void)
{
	/* XXX is this for real?? */
	return GIICONFDIR + GIITAGLEN;
}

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
	struct gii_device *dev;
	
	if((src = calloc(1, sizeof(*src))) == NULL) {
		DPRINT_CORE("! calloc failed\n");
		return GGI_ENOMEM;
	}
	
	source_INIT_DEVICES(src);
	src->mask = emNothing;
	src->setmask = inp->setmask;
	src->impl.inp = inp;
	src->origin = _origins;
	src->impl.next_origin = _origins;
	src->flags = GII_SRCFLAG_OPENING;
	
	if(reactor->bind(src) < 0) {
		DPRINT_CORE("! could not bind reactor to source\n");
		free(src);
		return GGI_EUNKNOWN;
	}
	
	input_ADD_SOURCE(inp, src);
	
	if(init(src, target, options, argptr) < 0) {
		DPRINT_CORE("! init failed\n");
		/* if init failed, close must not be called */
		src->ops.close = NULL;
		_giiCloseSource(src);
		input_REM_SOURCE(inp, src);
		free(src);
		return GGI_EUNKNOWN;
	}
	
	
	DPRINT_CORE("- source attached: \"%s:%s\",%p -> origin 0x%x\n",
		    target, options, argptr, src->origin);
	
	_origins += GII_MAXDEVICES;
	
	/* now that the source is up, send all devices event */
	source_FOREACH_DEVICE(src, dev)
		_giiSendDevInfo(src, dev);
	
	src->flags &= ~GII_SRCFLAG_OPENING;
	src->impl.scope = scope;
	
	/* notify the observers */
	ggNotifyObservers(&pub_src_change, GII_PUBLISH_SOURCE_OPENED, src);
	ggNotifyObservers(&inp->pub_src_change, GII_PUBLISH_SOURCE_OPENED,src);
	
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
giiClose(gii_input stem, uint32_t target)
{
	struct gii_source *src;
	struct gii_input  *inp;
	
	DPRINT_CORE("giiClose(%p, 0x%x)\n", stem, target);
	
	inp = GII_INPUT(stem);
	
	if(target == GII_EV_TARGET_ALL) {
		while((src = input_FIRST_SOURCE(inp))) {
			_giiCloseSource(src);
			input_REM_SOURCE(inp, src);
			free(src);
		}
		inp->canmask = emNothing;
		return GGI_OK;
	}
	
	target &= GII_SOURCEMASK;
	
	input_FOREACH_SOURCE(inp, src)
		if(GII_IS_SAME_SOURCE(src->origin, target)) {
			_giiCloseSource(src);
			input_REM_SOURCE(inp, src);
			free(src);
			_updateMask(inp);
			return GGI_OK;
		}
	
	return GGI_ENOTFOUND;
}

int
giiTransfer(gii_input s1, gii_input s2, uint32_t target)
{
	struct gii_input  *inp1, *inp2;
	struct gii_source *src;
	int res;
	
	DPRINT_MISC("giiTransfer(%p, %p, 0x%x)\n", s1, s2, target);
	
	inp1 = GII_INPUT(s1);
	inp2 = GII_INPUT(s2);
	
	input_FOREACH_SOURCE(inp1, src)
		if(GII_IS_SAME_SOURCE(src->origin,target))
			break;
	
	if (src == NULL)
		return GGI_ENOTFOUND;
	
	if ((res = reactor->transfer(src, inp2)) != GGI_OK) {
		DPRINT_CORE("! reactor couldn't transfer source\n");
		return res;
	}
	
	input_REM_SOURCE(inp1, src);
	input_ADD_SOURCE(inp2, src);
	
	/* update the inputs mask */
	inp2->canmask |= src->mask;
	if (src->ops.setmask)
		src->ops.setmask(src, inp1->setmask);
	src->setmask = inp1->setmask;
	
	_updateMask(inp1);
	
	return GGI_OK;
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
	} while(reactor->poll(inp, timeout) > 0);
	
	return tmpmask;
}

int
giiEventRead(gii_input stem, gii_event *ev, gii_event_mask mask)
{
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiEventRead(%p, %p, 0x%x)\n", stem, ev, mask);
	
	inp = GII_INPUT(stem);
	
	if (! (mask & inp->queue.seen))
		/*  block until an event comes in.  */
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
	
	inp->setmask = evm;
	
	input_FOREACH_SOURCE(inp, src) {
		if(src->ops.setmask)
			/*  This might result in devices to be
			 *  closed or brought back, as well as
			 *  lowlevel event (un)registrations.
			 */
			src->ops.setmask(src, evm);
		/* change after, so that the source can now the old one */
		src->setmask = evm;
	}
	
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
	
	return inp->setmask;
}

int
giiEventSend(gii_input stem, gii_event *ev)
{
	struct gii_source *src;
	struct gii_input *inp;

	DPRINT_EVENTS("giiEventSend(%p, %p)\n", stem, ev);
	
	inp = GII_INPUT(stem);
	
	_giiEvTimestamp(ev);
	
	/* XXX FIXME! We should allow this to be or-ed in */
	ev->any.origin = GII_EV_ORIGIN_SENDEVENT;
	
	if (ev->any.target == GII_EV_TARGET_QUEUE)
		return _giiEvQueueAdd(inp, ev);
	
	/* XXX Intercept protocol events (handled by libgii)) like devinfo requests etc.
	 * only other events are passed to the sources.
	 */
	
	if(ev->any.target == GII_EV_TARGET_ALL) {
		input_FOREACH_SOURCE(inp, src)
			if(src->ops.event)
				src->ops.event(src, ev);
	}
	else
		input_FOREACH_SOURCE(inp, src)
			if(GII_IS_SAME_SOURCE(src->origin,ev->any.target))
				if(src->ops.event)
					return src->ops.event(src, ev);
	
	return GGI_EEVNOTARGET;
}


int
giiQueryDeviceInfo(gii_input stem, uint32_t origin,
		   struct gii_cmddata_devinfo *info)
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
		uint32_t origin,
		uint32_t valnumber,
		struct gii_cmddata_valinfo *info)
{
	struct gii_device *dev;
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiQueryValInfo(%p, 0x%x, %i, %p)\n",
		      stem,origin,valnumber,info);
	
	inp = GII_INPUT(stem);
	
	dev = _giiFindDevice(inp,origin);
	if (dev) {
		if (valnumber >= dev->devinfo->num_valuators)
			return GGI_ENOSPACE;
		*info = dev->valinfo[valnumber];
		return 0;
	}
	return GGI_ENOMATCH;
}


static int
_giiInit(struct gg_api* api)
{
	char *str;
	int l;

	str = getenv("GII_DEBUGSYNC");
	if (str != NULL)
		_giiDebug |= DEBUG_SYNC;
	
	str = getenv("GII_DEBUG");
	if (str != NULL) {
		_giiDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("- %s debugging=%d\n",
			    DEBUG_ISSYNC ? "sync":"async",
			    _giiDebug);
	}
	
	/* if GII_CONFIG is set, use that */
	str = getenv("GII_CONFIG");
	if(str)
		if(ggLoadConfig(str, &_gii_confhandle) == GGI_OK)
			goto have_config;
	
	/* if $HOME/.ggi/libgii.conf exists, use that */
	l = strlen(getenv("HOME")) + 6 + strlen(GIICONFFILE) + 1;
	str = malloc(l);
	if (str) {
		ggstrlcpy(str, getenv("HOME"), l);
		ggstrlcat(str, "/.gii/", l);
		ggstrlcat(str, GIICONFFILE, l);
		l = ggLoadConfig(str, &_gii_confhandle);
		free(str);
		if(l == GGI_OK)
			goto have_config;
	}
	/* try default location */
	l = strlen(giiGetConfDir()) + 1 + strlen(GIICONFFILE) + 1;
	str = malloc(l);
	if (str) {
		ggstrlcpy(str, giiGetConfDir(), l);
		ggstrlcat(str, "/", l);
		ggstrlcat(str, GIICONFFILE, l);
		l = ggLoadConfig(str, &_gii_confhandle);
		free(str);
		if(l == GGI_OK)
			goto have_config;
	}
	
	DPRINT_CORE("! fatal error - could not find libgii config\n");
	return GGI_ENOFILE;
	
	
have_config:
	
	if((reactor = _giiInitReactor()) == NULL) {
		DPRINT_CORE("! fatal error - could not install reactor\n");
		ggFreeConfig(_gii_confhandle);
		return GGI_EUNKNOWN;
	}
	
	INIT_PUBLISHER(&pub_src_change);

	_giiInitBuiltins();
	
	return GGI_OK;
}


static void
_giiExit(struct gg_api* api)
{
	DPRINT_CORE("- really destroying.\n");

	ggClearPublisher(&pub_src_change);
	
	_giiExitReactor(reactor);
	
	_giiExitBuiltins();
	
	ggFreeConfig(_gii_confhandle);
	
	DPRINT_CORE("- done!\n");
	
	/* gcc warning */
	api = NULL;
}

int
giiInit(void)
{
	/* XXX not clear yet whose responsability */
	if(ggInit() < 0) {
		printf("*** could not initialize libgg.\n");
		return -1;
	}
	
	DPRINT_CORE("giiInit()\n");
	
	return ggInitAPI(NULL, &_gii_api);
}

int
giiExit(void)
{
	DPRINT_CORE("giiExit()\n");
	
	ggExit();
	
	return ggExitAPI(&_gii_api);
}

static void
_giiShowDevice(struct gii_device *dev) {
	struct gii_cmddata_devinfo *DI;
	
	DI = dev->devinfo;
	
	printf("        [device] origin=0x%08x\n"
	       "                 name=\"%s\"\n"
	       "                 vendor=0x%08x product=0x%08x generate=0x%08x\n"
	       "                 registers=%d buttons=%d valuators=%d\n", 
	       dev->origin,
	       DI->devname,
	       DI->vendor_id, DI->product_id, DI->can_generate,
	       DI->num_registers, DI->num_buttons, DI->num_valuators);
}

static void
_giiShowSource(struct gii_source *src) {
	struct gii_device *dev;
	
	printf("    [source] origin=0x%08x\n"
	       "             driver=\"%s\" version=\"%s\"\n"
	       "             setmask=0x08x mask=0x%08x flags=0x%08x\n"
	       "             priv=%p scope=%p\n",
	       src->origin,
	       src->driver, src->version,
	       src->setmask, src->mask, src->flags,
	       src->priv, src->impl.scope);
	
	source_FOREACH_DEVICE(src, dev)
		_giiShowDevice(dev);
}

static void
_giiShowInput(struct gii_input *inp) {
	struct gii_source *src;
	
	printf("[input] %p\n"
	       "        setmask=0x08x canmask=0x%08x\n",
	       (void*)inp,
	       inp->setmask, inp->setmask);
	
	input_FOREACH_SOURCE(inp, src)
		_giiShowSource(src);
}

void
_giiDumpInput(struct gg_api *api, struct gg_stem *stem) {
	_giiShowInput(GII_INPUT(stem));
}

static struct gg_publisher* _giiGetPublisher(struct gg_api * api,
					     struct gg_stem * stem,
					     int code) {
	if (stem) {
		switch(code) {
		case GII_PUBLISHER_SOURCE_CHANGE:
			return &(GII_INPUT(stem)->pub_src_change);
		default:
			return NULL;
		}
	}

	switch(code) {
	case GII_PUBLISHER_SOURCE_CHANGE:
		return &pub_src_change;
	default:
		return NULL;
	}
}
