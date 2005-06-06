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

/* TTT: keep a pool of empty reactions to avoid malloc/free calls ? */
static struct gii_reaction*
_giiReaction(struct gii_source *src, int type, gii_link *lnk)
{
	struct gii_reaction *rea;
	
	if((rea = calloc(1, sizeof(*rea))) == NULL)
		return NULL;
	
	rea->type = type;
	rea->link = lnk;
	rea->src  = src;
	
	*rea->link = 0;
	REACTION_SOURCE_ADD(rea, src);
	
	return rea;
}

static int
_giiWatchFD(struct gii_source *src, gii_link *lnk, int  fd, int mode)
{
	struct gii_reaction *rea;

	if((rea = _giiReaction(src, REACTION_FD, lnk)) == NULL) {
		return GGI_ENOMEM;
	}

	rea->fd.fd   = fd;
	rea->fd.mode = mode;
	
	if(mode & GII_FD_READ)
		FD_SET(fd, &src->impl.inp->reactor.rfds);
	if(mode & GII_FD_WRITE)
		FD_SET(fd, &src->impl.inp->reactor.wfds);
	if(mode & GII_FD_EXCEPT)
		FD_SET(fd, &src->impl.inp->reactor.efds);
	
	INPUT_ADD_FD(rea, src->impl.inp);
	
	return GGI_OK;
}

static int
_giiWatchTimer(struct gii_source *src, gii_link *lnk, unsigned int msec)
{
	struct gii_reaction *rea;
	
	if((rea = _giiReaction(src, REACTION_TIMER, lnk)) == NULL) {
		return GGI_ENOMEM;
	}
	
	rea->timer.msec = msec;
	
	/* XXX reschedule */
	ggCurTime(&rea->timer.at);
	
	INPUT_ADD_TIMER(rea, src->impl.inp);
	
	return GGI_OK;
}

static int
_giiCancel(struct gii_source *src, gii_link *lnk)
{
	struct gii_reaction *rea;
	
	FOREACH_SOURCE_REACTION(rea, src)
		if(rea->link == lnk)
			break;
	
	if(rea == NULL)
		return GGI_ENOTFOUND;
	
	switch(rea->type) {
	case REACTION_FD:
		SOURCE_REM_REACTION(rea, src);
		break;
	case REACTION_TIMER:
		INPUT_REM_TIMER(rea, src->impl.inp);
		break;
	default:
		return GGI_EARGINVAL;
	}
	SOURCE_REM_REACTION(rea, src);
	free(rea);
	return GGI_OK;
}

static inline int
_giiCheckTimer(struct gii_input* inp)
{
	struct gii_reaction * rea;
	int timers;
	
	timers = 0;
	FOREACH_INPUT_TIMER(rea, inp) {
		if (!TIMER_EXHAUSTED(rea->timer.at))
			break;
		timers++;
		*rea->link = 1;
		rea->src->impl.reactions.seen++;
		/* XXX reschedule */
	}
	
	return timers;
}

static int
_giiPoll(struct gii_input* inp, struct timeval * tv)
{
	struct gii_reactor * r;
	struct gii_reaction * rea;
	struct gii_source * src;
	struct timeval ttv;
	int ret, evts;
	
	/* 1. check for exhausted timers */
	evts = _giiCheckTimers(inp);
	
	/* 2. wait on all fds */
	if(evts) {
		/* no need to wait */
		ttv.tv_sec  = 0;
		ttv.tv_usec = 0;
	} else {
		/* ttv = min(next timeout, tv) */
	}
	
	ret = select(inp->reactor.maxfd,
		     &inp->reactor.rfds,
		     &inp->reactor.wfds,
		     &inp->reactor.efds,
		     &ttv);
	
	if(ret < 0) {
		/* error in select? */
	} else if(ret > 0) {
		evts += ret;
		FOREACH_INPUT_FD(rea, inp) {
			if(GIIFDSET(rea->fd.fd)) {
				*rea->link = 1;
				rea->src->impl.reactions.seen++;
			}
		}
	}
	
	/* 3. recheck timers */
	evts += _giiCheckTimers(inp);
	
	/* 4. notify sources */
	FOREACH_SOURCE(src, inp) {
		if(src->impl.reactions.seen) {
			src->ops.poll(src);
			src->impl.reactions.seen = 0;
			FOREACH_SOURCE_REACTION(rea, src)
				*rea->link = 0;
		}
	}
	
	return evts;
}

static struct gii_reactor_ops ops = {
	&_giiPoll,
	&_giiCancel,
	&_giiWatchFD,
	&_giiWatchTimer,
	NULL,
	NULL
};

int
_giiReactorInstall(struct gii_input * inp)
{
	inp->reactop = &ops;
}

int
_giiReactorDestroy(struct gii_input * inp)
{
	inp->reactop = NULL;
}
