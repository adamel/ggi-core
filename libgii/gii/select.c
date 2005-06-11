/* $Id$
******************************************************************************

   LibGII - select(2)-based reactor implementation
   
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

#include <sys/types.h>
#include <sys/time.h>
#include <string.h>
#include <unistd.h>

static inline int
_cmptv(struct timeval *a, struct timeval *b)
{
	if (a->tv_sec  > b->tv_sec)  return -1;
	if (a->tv_sec  < b->tv_sec)  return 1;
	if (a->tv_usec > b->tv_usec) return -1;
	if (a->tv_usec < b->tv_usec) return 1;
	return 0;
}

/* TTT: keep a pool of empty reactions to avoid malloc/free calls ? */
static struct gii_reaction*
_giiReaction(struct gii_source *src, int type, gii_nerve *nrv)
{
	struct gii_reaction *rea;
	
	if((rea = calloc(1, sizeof(*rea))) == NULL)
		return NULL;
	
	rea->type   = type;
	rea->nerve  = nrv;
	rea->src    = src;
	
	*rea->nerve = 0;
	ADD_SOURCE_REACTION(src, rea);
	
	return rea;
}

static int
_giiWatchFD(struct gii_source *src, gii_nerve *nrv, int  fd, int mode)
{
	struct gii_reaction *rea;
	
	if((rea = _giiReaction(src, REACTION_FD, nrv)) == NULL) {
		return GGI_ENOMEM;
	}
	
	rea->fd.fd   = fd;
	rea->fd.mode = mode;
	
	/*  XXX. If the input is currently in use (if giiWatchFD() is
	 *  called during a poll) it is not a good idea to set those
	 *  now. It should rather be put into a temporary reaction
	 *  list, that will be merged at safer time (after the input
	 *  finishes its polling loop.
	 *
	 *  _giiQueueForEntering(struct gii_reaction *);
	 *  _giiQueueForLeaving(struct gii_reaction *);
	 *  _giiFlushReactionQueues(struct gii_input *);
	 */
	
	/*  XXX the fd is set just before select.
	    
	if(mode & GII_FD_READ)
		FD_SET(fd, &src->impl.inp->reactor.rfds);
	if(mode & GII_FD_WRITE)
		FD_SET(fd, &src->impl.inp->reactor.wfds);
	if(mode & GII_FD_EXCEPT)
		FD_SET(fd, &src->impl.inp->reactor.efds);
	*/
	ADD_INPUT_FD(src->impl.inp, rea);
	
	return GGI_OK;
}

static void
_schedule(struct gii_reaction *rea) {
	struct gii_reaction *tmp;
	
	ggCurTime(&rea->timer.at);
	rea->timer.at.tv_usec += (rea->timer.msec%1000) * 1000;
	rea->timer.at.tv_sec  += rea->timer.msec/1000
		                 + rea->timer.at.tv_usec/1000000;
	rea->timer.at.tv_usec %= 1000000;
	
	/* not a nice loop */
	FOREACH_INPUT_TIMER(rea->src->impl.inp, tmp) {
		if(_cmptv(&tmp->timer.at,&rea->timer.at) < 0) {
			ADD_INPUT_TIMER_BEFORE(rea->src->impl.inp,tmp,rea);
			return;
		}
		if(NEXT_INPUT_TIMER(tmp) == NULL) {
			ADD_INPUT_TIMER_AFTER(rea->src->impl.inp,tmp,rea);
			return;
		}
	}
	ADD_INPUT_TIMER_FIRST(rea->src->impl.inp, rea);
}

static int
_giiWatchTimer(struct gii_source *src, gii_nerve *nrv, unsigned int msec)
{
	struct gii_reaction *rea;
	
	if((rea = _giiReaction(src, REACTION_TIMER, nrv)) == NULL) {
		return GGI_ENOMEM;
	}
	
#define GII_MIN_TIMER 10 /* 10ms */
	if (msec < GII_MIN_TIMER)
		msec = GII_MIN_TIMER;
	
	rea->timer.msec = msec;
	_schedule(rea);
	
	return GGI_OK;
}

static int
_giiCutNerve(struct gii_source *src, gii_nerve *nrv)
{
	struct gii_reaction *rea;
	
	FOREACH_SOURCE_REACTION(src, rea)
		if(rea->nerve == nrv)
			break;
	
	if(rea == NULL)
		return GGI_ENOTFOUND;
	
	/*  XXX same as above. consider moving those to a temporary
	 *  'on the leaving' reaction list.
	 */
	
	switch(rea->type) {
	case REACTION_FD:
		REM_SOURCE_REACTION(src, rea);
		break;
	case REACTION_TIMER:
		REM_INPUT_TIMER(src->impl.inp, rea);
		break;
	default:
		return GGI_EARGINVAL;
	}
	REM_SOURCE_REACTION(src, rea);
	free(rea);
	return GGI_OK;
}

static inline int
_giiCheckTimers(struct gii_input* inp)
{
	struct gii_reaction * rea;
	int timers;
	struct timeval now;
	timers = 0;
	
	ggCurTime(&now);
	
	while((rea = FIRST_INPUT_TIMER(inp))) {
		/*
		 * This work because time is strictly monotonic, so
		 * the timer cannot be scheduled earlier than an already 
		 * exhausted one.
		 */
		if (_cmptv(&now, &rea->timer.at) < 0)
			break;
		timers++;
		*rea->nerve = 1;
		rea->src->impl.reactions.seen++;
		/*REM_INPUT_TIMER_FIRST(inp);*/
		REM_INPUT_TIMER(inp,rea);
		_schedule(rea);
	}
	
	return timers;
}

static int
_giiPoll(struct gii_input* inp, struct timeval * tv)
{
	struct gii_reaction * rea;
	struct gii_source * src;
	struct timeval ttv;
	int ret, evts;
	
	fd_set rfds;
	fd_set wfds;
	
	/* check for exhausted timers */
	evts = _giiCheckTimers(inp);
	
	/* give fds a try */
	if(evts) {
		/* no need to wait */
		ttv.tv_sec  = 0;
		ttv.tv_usec = 0;
	} else {
		if(tv) 
			ttv = *tv;
		if(FIRST_INPUT_TIMER(inp)) {
			
		}
		/* */
		/* ttv = min(next timeout, tv) */
	}
	
	FD_ZERO(&rfds);
	FD_ZERO(&wfds);
	FOREACH_INPUT_FD(inp, rea) {
		if((rea->fd.mode & GII_FD_READ))
			FD_SET(rea->fd.fd, &rfds);
		if((rea->fd.mode & GII_FD_WRITE))
			FD_SET(rea->fd.fd, &wfds);
	}
	
	ret = select(inp->reactor.maxfd, &rfds, &wfds, NULL, &ttv);
	
	if(ret < 0) {
		/* error in select? */
	} else if(ret > 0) {
		evts += ret; /* XXX Here or evts++ in the 'if' */
		FOREACH_INPUT_FD(inp, rea) {
			if(((rea->fd.mode & GII_FD_READ) &&
			    FD_ISSET(rea->fd.fd, &rfds)) ||
			   ((rea->fd.mode & GII_FD_WRITE) &&
			    FD_ISSET(rea->fd.fd, &wfds))) {
				*rea->nerve = 1;
				rea->src->impl.reactions.seen++;
			}
		}
	}
	
	/* recheck timers. XXX only on select timeout?*/
	evts += _giiCheckTimers(inp);
	
	/* notify sources */
	FOREACH_SOURCE(src, inp) {
		if(src->impl.reactions.seen) {
			/* Reactions can safely be
			 * registered/unregistered during this
			 * call. New sources can even be added to this
			 * input, However, the source cannot be closed
			 * immediatly as the result of this call.
			 */
			src->ops.poll(src);
			src->impl.reactions.seen = 0;
			FOREACH_SOURCE_REACTION(src, rea)
				*rea->nerve = 0;
		}
	}
	
	return evts;
}

static struct gii_reactor_ops ops = {
	&_giiPoll,
	&_giiCutNerve,
	&_giiWatchFD,
	&_giiWatchTimer,
	NULL,
	NULL
};

int
_giiReactorInstall(struct gii_input * inp)
{
	inp->reactop = &ops;
	
	return GGI_OK;
}

void
_giiReactorDestroy(struct gii_input * inp)
{
	inp->reactop = NULL;
}

void
_giiCutAllNerves(struct gii_source * src)
{
	struct gii_reaction * rea;
	
	while((rea = FIRST_SOURCE_REACTION(src)))
		_giiCutNerve(src, rea->nerve);
}
