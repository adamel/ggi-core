/* $Id$
******************************************************************************

   new LibGII implementation
   
   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1998 Jim Ursetto	[jim.ursetto@ggi-project.org]
   Copyright (C) 1998 Andrew Apted	[andrew.apted@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2005,2007 Eric Faurot	[eric.faurot@gmail.com]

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
#include <ggi/internal/gii-evqueue.h>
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

#define input_INIT_SOURCES(inp)     GG_LIST_INIT(&inp->sources)
#define input_FIRST_SOURCE(inp)     GG_LIST_FIRST(&inp->sources)
#define input_NEXT_SOURCE(inp,v)    GG_LIST_NEXT(v,impl->le0)
#define input_FOREACH_SOURCE(inp,v) GG_LIST_FOREACH(v,&inp->sources,impl->le0)
#define input_ADD_SOURCE(inp,v)     GG_LIST_INSERT_HEAD(&inp->sources,v,impl->le0)
#define input_REM_SOURCE(inp,v)     GG_LIST_REMOVE(v,impl->le0)

/*
******************************************************************************
**  Static variables
******************************************************************************
*/

static struct gii_reactor * reactor = NULL;

static uint32_t _origins          = GII_MAXDEVICES; /* next available */

static ggfunc_api_op_init gii_init;
static ggfunc_api_op_exit gii_exit;
static ggfunc_api_op_attach gii_attach;
static ggfunc_api_op_detach gii_detach;
static ggfunc_api_op_getenv gii_getenv;
static ggfunc_api_op_plug gii_plug;
static ggfunc_api_op_unplug gii_unplug;

static struct gg_api_ops gii_ops = {
	gii_init,
	gii_exit,
	gii_attach,
	gii_detach,
	gii_getenv,
	gii_plug,
	gii_unplug
};

static struct gg_api gii = GG_API_INIT("gii", 3, 0, &gii_ops);

struct gg_api * libgii = &gii;

#define GII_INPUT(stem) STEM_API_DATA(stem,(&gii), struct gii_input*)
#define GII_PRIV(stem) STEM_API_PRIV(stem,(&gii))

#ifndef HAVE_CONFFILE
extern const char const *_giibuiltinconf[];
#endif

/*
******************************************************************************
**  Init/Exit
******************************************************************************
*/

int
giiInit(void)
{
	return ggInitAPI(libgii);
}

int
giiExit(void)
{
	return ggExitAPI(libgii);
}

int
giiAttach(struct gg_stem *s)
{
	return ggAttach(libgii, s);
}

int
giiDetach(struct gg_stem *s)
{
	return ggDetach(libgii, s);
}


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
 * Queue an event on an input.  The event is first passed through all filters
 * registered on this input.
 */
static int
_giiQueueEvent(struct gii_input *inp, gii_event *ev)
{
	struct gii_source *src;
	
	DPRINT_EVENTS("_giiQueueEvent(%p, %p)\n", inp, ev);

	LIB_ASSERT(ev->any.type < evLast, "! bad event type");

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
	
	return _giiEvQueuePush(inp->queue, ev);
}

/*
 * Retreive an event from the input. Select the earliest one.
 * Returns event-size. 0 = fail.
 */
static int
_giiPickEvent(struct gii_input *inp, gii_event *ev, gii_event_mask mask)
{
	DPRINT_EVENTS("_giiPickEvent(%p, %p, 0x%x)\n", inp, ev, mask);
		
	if (_giiEvQueuePickFirst(inp->queue, ev, mask) != GGI_OK) {
		DPRINT_EVENTS("- no event queued for mask 0x%x\n", mask);
		return 0;
	}
	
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
	return _giiQueueEvent(src->impl->inp, &ev);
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
	
	return _giiQueueEvent(src->impl->inp, &ev);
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
		inp->canmask |= src->devmask;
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
	ev->any.size = size;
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
	
	if((src->impl->next_origin & GII_DEVICEMASK) == GII_DEVICEMASK ) {
		DPRINT_CORE("! origin overflowed.");
		return 0;
	}
	
	if((dev = calloc(1, sizeof(*dev))) == NULL) {
		DPRINT_CORE("! mem error.");
		return 0;
	}
	
	dev->devinfo = devinfo;
	dev->valinfo = valinfo;
	dev->origin = ++src->impl->next_origin;
	
	source_ADD_DEVICE(src, dev);
	
	src->devmask |= devinfo->can_generate;
	src->impl->inp->canmask |= src->devmask;
	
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
	
	if(src->devmask != mask) {
		src->devmask = mask;
		_updateMask(src->impl->inp);
	}
	
	return GGI_OK;
	
}

int
giiPostEvent(struct gii_source *src, gii_event *ev)
{
	DPRINT_EVENTS("giiPostEvent(%p, %p)\n", src, ev);
	
	/* block event if not in the current event mask */
	if(!(src->impl->inp->reqmask & (1 << ev->any.type))) {
		DPRINT_EVENTS("! blocking event type=%i origin=0x%08x\n",
			     ev->any.type, ev->any.origin);
		return GGI_EARGINVAL;
	}
	
	return _giiQueueEvent(src->impl->inp, ev);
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

/*
******************************************************************************
** User API
******************************************************************************
*/

int
giiOpen(gii_input stem, const char *input, void *argptr)
{
	int count;
	struct gg_target_iter   target;
	
	DPRINT_CORE("giiOpen(%p, \"%s\", %p)\n", stem, input, argptr);
	
	if(input == NULL)
		if((input = getenv("GII_INPUT")) == NULL)
			input = "input-default";
	
	count = 0;
	target.input  = input;
	target.config = libgii->config;
	ggConfigIterTarget(&target);
	GG_ITER_FOREACH(&target) {
		DPRINT("- adding \"%s\", \"%s\", %p\n",
		       target.target, target.options, argptr);
		if (ggPlugModule(libgii,
				 stem,
				 target.target,
				 target.options,
				 argptr))
			count += 1;
	}
	GG_ITER_DONE(&target);
	
	return count;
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
			giiCloseSource(src);
		}
		inp->canmask = emNothing;
		return GGI_OK;
	}
	
	target &= GII_SOURCEMASK;
	
	input_FOREACH_SOURCE(inp, src)
		if(GII_IS_SAME_SOURCE(src->origin, target)) {
			giiCloseSource(src);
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
	struct gii_device *dev;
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
	inp2->canmask |= src->devmask;
	if (src->ops.setmask)
		src->ops.setmask(src, inp1->reqmask);
	src->reqmask = inp1->reqmask;
	
	_updateMask(inp1);

	src->impl->inp = inp2;

	source_FOREACH_DEVICE(src, dev)
		_giiSendDevInfo(src, dev);

	return GGI_OK;
}

int
giiEventsQueued(gii_input stem, gii_event_mask mask)
{
	struct gii_input *inp;
	
	DPRINT_EVENTS("giiEventsQueued(%p, 0x%x)\n", stem, mask);
	
	inp = GII_INPUT(stem);
	
	return _giiEvQueueCount(inp->queue, mask);
}


gii_event_mask
giiEventPoll(gii_input stem, gii_event_mask mask, struct timeval *timeout)
{
	struct gii_input  *inp;
	gii_event_mask tmpmask;
	
	DPRINT_EVENTS("giiEventPoll(%p, 0x%x, %p)\n", stem, mask, timeout);

	inp = GII_INPUT(stem);

	if ((tmpmask = _giiEvQueueMask(inp->queue, mask))) {
		struct timeval zero;
		zero.tv_sec = zero.tv_usec = 0;
		if (reactor->poll(inp, &zero) < 0)
			return 0;
		return _giiEvQueueMask(inp->queue, mask);
	}

	for (;;) {
		if (reactor->poll(inp, timeout) < 0)
			return 0;
		if ((tmpmask = _giiEvQueueMask(inp->queue, mask)))
			break;
		/* Nothing so far, should we wait longer? */
		if (!timeout)
			continue;
		if (!timeout->tv_usec && !timeout->tv_sec)
			break;
	}
	
	return tmpmask;
}

int
giiEventRead(gii_input stem, gii_event *ev, gii_event_mask mask)
{
	struct gii_input  *inp;
	int r;
	
	DPRINT_EVENTS("giiEventRead(%p, %p, 0x%x)\n", stem, ev, mask);
	
	inp = GII_INPUT(stem);

	/* poll until we get an event */
	while((r = _giiPickEvent(inp, ev, mask)) == 0)
		giiEventPoll(stem, mask, NULL);

	return r;
}

int
giiSetEventMask(gii_input stem, gii_event_mask evm)
{
	struct gii_source *src;
	struct gii_input  *inp;
	
	DPRINT_EVENTS("giiSetEventMask(%p, 0x%x)\n", stem, evm);
	
	inp = GII_INPUT(stem);
	
	inp->reqmask = evm;
	
	input_FOREACH_SOURCE(inp, src) {
		if(src->ops.setmask)
			/*  This might result in devices to be
			 *  closed or brought back, as well as
			 *  lowlevel event (un)registrations.
			 */
			src->ops.setmask(src, evm);
		/* change after, so that the sources can know the old one */
		src->reqmask = evm;
	}
	
	/* Flush any events whose bit is 0 in the new mask.
	 * Is that really desireable ? Andy
	 */
	_giiEvQueueDrop(inp->queue, ~evm);
	
	return GGI_OK;
}

gii_event_mask
giiGetEventMask(gii_input stem)
{
	struct gii_input *inp;
	
	DPRINT_EVENTS("giiGetEventMask(%p)\n", stem);
	
	inp = GII_INPUT(stem);
	
	return inp->reqmask;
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
		return _giiQueueEvent(inp, ev);
	
	/* XXX Intercept protocol events (handled by libgii) like devinfo
	 * requests etc. only other events are passed to the sources.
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
giiKbhit(gii_input inp)
{
	struct timeval t = { 0, 0 };

	return (giiEventPoll(inp, emKeyPress | emKeyRepeat, &t)
		!= emZero);
}

int
giiGetc(gii_input inp)
{
	gii_event ev;

	/* Block until we get a key. */
	giiEventRead(inp, &ev, emKeyPress | emKeyRepeat);

	return ev.key.sym;
}


static int _source_next(struct gii_source_iter *iter)
{
	struct gii_source *src;

	src = (struct gii_source *)iter->_state;

	while (src) {
		iter->origin = src->origin;
		iter->src = iter->_state;
		iter->_state = input_NEXT_SOURCE(iter->stem, src);
		return ITER_YIELD;
	}
	return ITER_DONE;
}

int giiIterSources(struct gii_source_iter *iter)
{
	struct gii_input *inp;

	DPRINT("giiIterSource(%p)\n", iter);

	inp = GII_INPUT(iter->stem);
	GG_ITER_PREPARE(iter, _source_next, NULL);
	iter->src = NULL; 
	iter->_state = input_FIRST_SOURCE(inp);
	return GGI_OK;
}

static int _device_next(struct gii_device_iter *iter)
{
	struct gii_device *dev;

	dev = (struct gii_device *)iter->_state;

	while (dev) {
		iter->origin = dev->origin;
		iter->devinfo = *dev->devinfo;
		iter->_state = source_NEXT_DEVICE(iter->stem, dev);
		return ITER_YIELD;
	}
	return ITER_DONE;
}

int giiIterDevices(struct gii_device_iter *iter)
{
	struct gii_device *dev = NULL;
	struct gii_source *src = NULL;
	struct gii_input *inp;

	DPRINT("giiIterDevice(%p)\n", iter);

	inp = GII_INPUT(iter->stem);
	if (iter->src == NULL) {
		input_FOREACH_SOURCE(inp, src) {
			if (!GII_IS_SAME_SOURCE(src->origin, iter->source_origin))
				continue;
			dev = source_FIRST_DEVICE(src);
			break;
		}
	} else {
		src = iter->src;
		dev = source_FIRST_DEVICE(src);
	}

	GG_ITER_PREPARE(iter, _device_next, NULL);
	iter->_state = dev;
	if (dev) {
		iter->devinfo = *dev->devinfo;
	} else {
		memset(&iter->devinfo, 0,
			sizeof(struct gii_cmddata_devinfo));
	}
	return GGI_OK;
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
	       "             module=%s v%i.%i\n"
	       "             reqmask=0x%08x devmask=0x%08x flags=0x%08x\n"
	       "             priv=%p",
	       src->origin,
	       src->plugin.module->name,
	       src->plugin.module->version.major,
	       src->plugin.module->version.minor,
	       src->reqmask, src->devmask, src->flags,
	       src->priv);
	
	source_FOREACH_DEVICE(src, dev)
		_giiShowDevice(dev);
}

static void
_giiShowInput(struct gii_input *inp) {
	struct gii_source *src;
	
	printf("[input] %p\n"
	       "        reqmask=0x%08x canmask=0x%08x\n",
	       (void*)inp,
	       inp->reqmask, inp->canmask);
	
	input_FOREACH_SOURCE(inp, src)
		_giiShowSource(src);
}

static void
_giiDump(struct gg_api *api, struct gg_stem *stem) {
	_giiShowInput(GII_INPUT(stem));
}


static int
_giiController(void *arg, uint32_t cmd, void *data)
{
#if 0
	struct gg_api * api = arg;

	/* XXX Finish this. */
	switch(cmd) {
		
		
	case GII_CTL_DUMP:
		break;
	case GII_CTL_GETENV:
		break;
		
	default:
		return GGI_ENOFUNC;
	}
	
	return 0;
#endif

	return GGI_ENOFUNC;
}


int
giiCloseSource(struct gii_source *src)
{
	struct gii_device *dev;
	gii_cmd_nodata_event ev;

	DPRINT_CORE("giiCloseSource(%p)\n", src);

	if(src->flags & GII_SRCFLAG_CLOSING) {
		DPRINT_CORE("! source is already being closed.\n");
		return GGI_EBUSY;
	}
	
	/* forbid further registration on this source */
	src->flags |= GII_SRCFLAG_CLOSING;
	
	/* notify the observers */
	ggBroadcast(libgii->channel, GII_OBSERVE_SOURCE_CLOSED, src);
	ggBroadcast(src->plugin.channel, GII_OBSERVE_SOURCE_CLOSED, src);
	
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
	
	ggDelChannel(src->plugin.channel);
	src->plugin.channel = NULL;
	
	/* remove the source from the input */
	input_REM_SOURCE(inp, src);

	/* free the module */
	free(src->impl);
	free(src);

	return GGI_OK;
}


/***********************************************************************
API ops
***********************************************************************/


static int
gii_init(struct gg_api* api)
{
	char *str;
	const char * confdir;
	int l;

	LIB_ASSERT(api == libgii, "API mismatch!");
	
	ggSetController(api->channel, _giiController);
	
	str = getenv("GII_DEBUGSYNC");
	if (str != NULL)
		api->debug |= DEBUG_SYNC;
	
	str = getenv("GII_DEBUG");
	if (str != NULL) {
		api->debug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("- %s debugging=%d\n",
			    DEBUG_ISSYNC ? "sync":"async",
			    api->debug);
	}

#ifdef HAVE_CONFFILE
	/* if GII_CONFIG is set, use that */
	str = getenv("GII_CONFIG");
	if(str)
		if(ggLoadConfig(str, &api->config) == GGI_OK)
			goto have_config;
	
	/* if $HOME/.ggi/libgii.conf exists, use that */
	l = strlen(getenv("HOME")) + 6 + strlen(GIICONFFILE) + 1;
	str = malloc(l);
	if (str) {
		ggstrlcpy(str, getenv("HOME"), l);
		ggstrlcat(str, "/.ggi/", l);
		ggstrlcat(str, GIICONFFILE, l);
		l = ggLoadConfig(str, &api->config);
		free(str);
		if(l == GGI_OK)
			goto have_config;
	}
	/* try default location */
	str = NULL;
	confdir = ggGetEnv(libgii, "CONFDIR");
	if (confdir != NULL) {
		l = strlen(confdir) + 1 + strlen(GIICONFFILE) + 1;
		str = malloc(l);
	}
	if (str) {
		ggstrlcpy(str, confdir, l);
		ggstrlcat(str, "/", l);
		ggstrlcat(str, GIICONFFILE, l);
		l = ggLoadConfig(str, &api->config);
		free(str);
		if(l == GGI_OK)
			goto have_config;
	}
	
	DPRINT_CORE("! fatal error - could not find libgii config\n");
	return GGI_ENOFILE;
#else
	{
		char arrayconf[40];
		snprintf(arrayconf, sizeof(arrayconf),
			"array@%p", (const void *)_giibuiltinconf);
		l = ggLoadConfig(arrayconf, &api->config);
		if (l == GGI_OK)
			goto have_config;

		DPRINT_CORE("! fatal error - "
			"could not load builtin config\n");
		return l;
	}
#endif
	
have_config:
	
	if((reactor = _giiInitReactor()) == NULL) {
		DPRINT_CORE("! fatal error - could not install reactor\n");
		ggFreeConfig(api->config);
		return GGI_EUNKNOWN;
	}
	
	_giiInitBuiltins();
	
	return GGI_OK;
}


static void
gii_exit(struct gg_api* api)
{
	LIB_ASSERT(api == libgii, "API mismatch!");

	DPRINT_CORE("- really destroying.\n");

	_giiExitReactor(reactor);
	
	_giiExitBuiltins();
	
	ggFreeConfig(api->config);
	api->config = NULL;
	
	DPRINT_CORE("- done!\n");
}

/*
 * Allocate memory for an input descriptor and initialize it.
 * It also allocates an event queue.
 */
static int
gii_attach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp;
	int err;

	LIB_ASSERT(api == libgii, "API mismatch!");
	
	err = GGI_ENOMEM;
	if((inp = calloc(1, sizeof(struct gii_input))) == NULL) {
		DPRINT_CORE("! could not allocate input struct.\n");
		goto fail;
	}
	
	input_INIT_SOURCES(inp);
	
	inp->queue = _giiEvQueueNew();
	if(!inp->queue) {
		DPRINT_CORE("! could not allocate input queue.\n");
		goto fail;
	}
	
	if ((err = reactor->init(inp)) != GGI_OK) {
		DPRINT_CORE("! could not install reactor on input.\n");
		goto fail;
	}
	
	/* By default, we listen to all events */
	inp->canmask = emNothing;
	inp->reqmask = emAll;
	
	GII_PRIV(stem) = inp;

	return GGI_OK;
 fail:
	if(inp) {
		if(inp->queue)
			_giiEvQueueDel(inp->queue);
		free(inp);
	}
	return err;
	/* gcc warning */
	api = NULL;
}

/* Frees an input */
static void
gii_detach(struct gg_api* api, struct gg_stem *stem)
{
	struct gii_input *inp;

	LIB_ASSERT(api == libgii, "API mismatch!");
	
	inp = GII_INPUT(stem);
	
	/* close all sources */
	giiClose(stem, GII_EV_TARGET_ALL);
	
	/* destroy queue */
	_giiEvQueueDel(inp->queue);
			
	/* destroy reactor */
	reactor->exit(inp);
	
	free(inp);
	
	/* gcc warning */
	api = NULL;
}


static const char *
gii_getenv(struct gg_api * api, const char *var)
{
	LIB_ASSERT(api == libgii, "API mismatch!");

	if (!strcmp(var, "CONFDIR")) {
		return GIICONFDIR + GIITAGLEN;
	}
	if (!strcmp(var, "DLSYMBOL")) {
		return "GIIdlinit";
	}
	return NULL;
}

static int
gii_plug(struct gg_api * api,
	 struct gg_module *_module,
	 struct gg_stem *stem,
	 const char * argstr,
	 void *argptr,
	 struct gg_plugin **res)
{
	/*
	**  XXX closing a module may require to call updateMask,
	**  or perform other input state adpatation. But we do not
	**  know if this must always be done. In some cases, we will
	**  be closing several module, and adapt the state after.
	**  so we must probably add flags to the input that specify
	**  if certain action must be taken when closing a module.
	*/
	struct gii_input *inp;
	struct gii_source *src;
	struct gii_device *dev;
	
	struct gii_module_source *module;

	LIB_ASSERT(api == libgii, "API mismatch!");
	LIB_ASSERT(_module->klass == GII_MODULE_SOURCE,
		   "module is not a source!");
	
	module = (struct gii_module_source*)_module;
	
	inp = GII_INPUT(stem);
	
	if((src = calloc(1, sizeof(*src))) == NULL) {
		DPRINT_CORE("! calloc failed\n");
		return GGI_ENOMEM;
	}

	if((src->impl = calloc(1, sizeof(*src->impl))) == NULL) {
		DPRINT_CORE("! calloc failed\n");
		free(src);
		return GGI_ENOMEM;
	}

	src->plugin.stem = stem;
	src->plugin.module = _module;
	
	source_INIT_DEVICES(src);
	
	src->devmask = emNothing;
	src->reqmask = inp->reqmask;
	src->impl->inp = inp;
	src->origin = _origins;
	src->impl->next_origin = _origins;
	src->flags = GII_SRCFLAG_OPENING;
	if((src->plugin.channel = ggNewChannel(src, NULL)) == NULL) {
		DPRINT_CORE("! could not alloc channel\n");
		free(src->impl);
		free(src);
		return GGI_ENOMEM;
	}
	
	if(reactor->bind(src) < 0) {
		DPRINT_CORE("! could not bind reactor to source\n");
		ggDelChannel(src->plugin.channel);
		free(src->impl);
		free(src);
		return GGI_EUNKNOWN;
	}
	
	input_ADD_SOURCE(inp, src);
	
	if(module->init(src, _module->name, argstr, argptr) < 0) {
		DPRINT_CORE("! init failed\n");
		/*
		  if init failed, close must not be called,
		  so we set it to NULL.further more, we need to
		  bypass ggCloseModule because the scope will be
		  deleted by ggOpenModule. Technically, the module
		  is not opened until ggOpenModule returns, so
		  it cannot be closed by ggCloseModule.
		*/
		src->ops.close = NULL;
		gii_unplug(libgii, (struct gg_plugin *)src);
		return GGI_EUNKNOWN;
	}
	
	DPRINT_CORE("- source attached: \"%s:%s\",%p -> origin 0x%x\n",
		    _module->name, argstr, argptr, src->origin);
	
	_origins += GII_MAXDEVICES;
	
	/* now that the source is up, send all devices event */
	source_FOREACH_DEVICE(src, dev)
		_giiSendDevInfo(src, dev);
	
	src->flags &= ~GII_SRCFLAG_OPENING;
		
	/* notify the observers */
	ggBroadcast(api->channel,
		    GII_OBSERVE_SOURCE_OPENED, src);
	ggBroadcast(GG_STEM_API_CHANNEL(stem, api),
		    GII_OBSERVE_SOURCE_OPENED, src);
	
	*res = &(src->plugin);
	
	return GGI_OK;
}


static int
gii_unplug(struct gg_api * api, struct gg_plugin *plugin)
{
	LIB_ASSERT(api == libgii, "API mismatch!");

	return giiCloseSource((struct gii_source *)plugin);
}
