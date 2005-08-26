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
#include <ggi/internal/gii_debug.h>

#include <sys/types.h>
#include <sys/time.h>
#include <string.h>
#include <unistd.h>


struct gii_reaction_fd {

	int fd;
	int mode;
};

struct gii_reaction_timer {

	unsigned msec;  /* timeout   */
	struct timeval at;
};

struct gii_reaction {
	
	int                type;
	struct gii_source *src;
	uint32_t          *nerve; /* user slot for event notification */
	
	GG_LIST_ENTRY(gii_reaction) r_src;
	GG_LIST_ENTRY(gii_reaction) r_inp;
	
	union _gii_reaction_any {
		struct gii_reaction_fd     fd;
		struct gii_reaction_timer  timer;
	} r;
};

struct gii_reactor_inp {
	
	/* registered reactions, organized by type */
	
	GG_LIST_HEAD(,gii_reaction) r_fds;
	GG_LIST_HEAD(,gii_reaction) r_timers;
	
	int        maxfd;
	fd_set     rfds;
	fd_set     wfds;
	fd_set     efds;
};

struct gii_reactor_src {
	
	GG_LIST_HEAD(,gii_reaction) rcts;  /* list for this source */
	
	int seen; /* number of reactions that were triggered */
};

#define SOURCE_REACTOR(src) \
           ((struct gii_reactor_src*)(src->impl.reactor))
#define SOURCE_REACTIONS(src) \
           (&(SOURCE_REACTOR(src)->rcts))
#define FIRST_SOURCE_REACTION(src) \
            GG_LIST_FIRST(SOURCE_REACTIONS(src))
#define FOREACH_SOURCE_REACTION(src, rea) \
            GG_LIST_FOREACH(rea,SOURCE_REACTIONS(src),r_src)
#define ADD_SOURCE_REACTION(src, rea) \
            GG_LIST_INSERT_HEAD(SOURCE_REACTIONS(src),rea,r_src)
#define REM_SOURCE_REACTION(src, rea) \
            GG_LIST_REMOVE(rea,r_src)


#define INPUT_REACTOR(inp) ((struct gii_reactor_inp*)(inp->reactor))

#define INPUT_FDS(inp)     (&(INPUT_REACTOR(inp)->r_fds))
#define FOREACH_INPUT_FD(inp, rea) GG_LIST_FOREACH(rea,INPUT_FDS(inp),r_inp)
#define ADD_INPUT_FD(inp, rea) GG_LIST_INSERT_HEAD(INPUT_FDS(inp),rea,r_inp)
#define REM_INPUT_FD(inp, rea) GG_LIST_REMOVE(rea,r_inp)

/* 
 * Use LIST, because we often need to remove random elements to
 * reschedule then later.
 */
#define INPUT_TIMERS(inp)     (&(INPUT_REACTOR(inp)->r_timers))

#define FOREACH_INPUT_TIMER(inp, rea) \
            GG_LIST_FOREACH(rea,INPUT_TIMERS(inp),r_inp)
#define FIRST_INPUT_TIMER(inp) \
            GG_LIST_FIRST(INPUT_TIMERS(inp))
#define ADD_INPUT_TIMER_FIRST(inp, rea) \
            GG_LIST_INSERT_HEAD(INPUT_TIMERS(inp),rea,r_inp)
#define ADD_INPUT_TIMER_AFTER(inp, rea, ref) \
            GG_LIST_INSERT_AFTER(ref,rea,r_inp)
#define ADD_INPUT_TIMER_BEFORE(inp, rea, ref) \
            GG_LIST_INSERT_BEFORE(ref,rea,r_inp)
#define REM_INPUT_TIMER(inp, rea) \
            GG_LIST_REMOVE(rea,r_inp)
#define NEXT_INPUT_TIMER(rea) \
            GG_LIST_NEXT(rea,r_inp)


/* a > b  -> -1 
 * a = b  ->  1
 * a < b  ->  0
 */
static inline int
_cmptv(struct timeval *a, struct timeval *b)
{
	if (a->tv_sec  > b->tv_sec)  return -1;
	if (a->tv_sec  < b->tv_sec)  return 1;
	if (a->tv_usec > b->tv_usec) return -1;
	if (a->tv_usec < b->tv_usec) return 1;
	return 0;
}

/* XXX It is a good idea to define a reaction pool and allocate new memory
 * only if the pool is empty, especially for short living reactions (timers)
 */

static struct gii_reaction*
_new_reaction(struct gii_source *src, int type, uint32_t *nrv)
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
_watch_fd(struct gii_source *src, uint32_t *nrv, int  fd, int mode)
{
	struct gii_reaction *rea;
	
	if ((mode & (GII_NERVE_FD_READ | GII_NERVE_FD_WRITE)) == 0) {
		DPRINT_CORE("! invalid mode for fd event.\n");
		return GGI_EARGINVAL;
	}
	
	if((rea = _new_reaction(src, GII_NERVE_FD, nrv)) == NULL) {
		DPRINT_CORE("! cannot allocate reaction.\n");
		return GGI_ENOMEM;
	}
	
	rea->r.fd.fd   = fd;
	rea->r.fd.mode = mode;
	
	ADD_INPUT_FD(src->impl.inp, rea);
	
	return GGI_OK;
}

static void
_schedule(struct gii_reaction *rea) {
	struct gii_reaction *tmp;
	
	ggCurTime(&rea->r.timer.at);
	rea->r.timer.at.tv_usec += (rea->r.timer.msec%1000) * 1000;
	rea->r.timer.at.tv_sec  += rea->r.timer.msec/1000
		+ rea->r.timer.at.tv_usec/1000000;
	rea->r.timer.at.tv_usec %= 1000000;
	
	/* XXX: not a nice loop */
	FOREACH_INPUT_TIMER(rea->src->impl.inp, tmp) {
		if(_cmptv(&tmp->r.timer.at,&rea->r.timer.at) < 0) {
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
_watch_timer(struct gii_source *src, uint32_t *nrv, unsigned int msec)
{
	struct gii_reaction *rea;
	
	if((rea = _new_reaction(src, GII_NERVE_TIMER, nrv)) == NULL) {
		return GGI_ENOMEM;
	}
	
/* XXX: make this configurable? */
#define GII_MIN_TIMER 10 /* ms */
	if (msec < GII_MIN_TIMER)
		msec = GII_MIN_TIMER;
	
	rea->r.timer.msec = msec;
	_schedule(rea);
	
	return GGI_OK;
}



static inline int
_check_timers(struct gii_input* inp)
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
		if (_cmptv(&now, &rea->r.timer.at) < 0)
			break;
		timers++;
		*rea->nerve = 1;
		SOURCE_REACTOR(rea->src)->seen++;
		REM_INPUT_TIMER(inp,rea);
		/* XXX we do not reschedule the reactor. the device must
		   register a new timer to continue.
		   this also meeans that 
		/* _schedule(rea); */
	}
	
	return timers;
}

static int
_select_poll(struct gii_input* inp, struct timeval * tv)
{
	struct gii_reaction * rea;
	struct gii_source * src;
	struct timeval ttv;
	struct timeval *ptv;
	int ret, evts;
	fd_set rfds;
	fd_set wfds;
	
	/* see later */
start_over:
	
	/* check for exhausted timers */
	evts = _check_timers(inp);
	
	/* set timer for select */
	if(evts) {
		/* some timers have exhausted, so no need to wait */
		ttv.tv_sec  = 0;
		ttv.tv_usec = 0;
		ptv = &ttv;
		goto prepare_fds;
	}
	
	rea = FIRST_INPUT_TIMER(inp);
	if(rea == NULL) {
		/* not timers */
		if(tv == NULL)
			ptv = NULL;
		else {
			ttv = *tv;
			ptv = &ttv;
		}
		goto prepare_fds;
	}
	
	if(tv == NULL) {
		ttv = rea->r.timer.at;
		ptv = &ttv;
		goto prepare_fds;
	}
	
	if(_cmptv(tv, &rea->r.timer.at) < 0) {
		/* rea will happen before... */
		ttv = rea->r.timer.at;
		ptv = &ttv;
		goto prepare_fds;
	}
	ttv = *tv;
	ptv = &ttv;
	
prepare_fds:
	
	FD_ZERO(&rfds);
	FD_ZERO(&wfds);
	FOREACH_INPUT_FD(inp, rea) {
		if((rea->r.fd.mode & GII_NERVE_FD_READ))
			FD_SET(rea->r.fd.fd, &rfds);
		if((rea->r.fd.mode & GII_NERVE_FD_WRITE))
			FD_SET(rea->r.fd.fd, &wfds);
	}
	
	/* select */
	ret = select(INPUT_REACTOR(inp)->maxfd, &rfds, &wfds, NULL, &ttv);
	
	if(ret < 0) {
		DPRINT_CORE("! error %i in select.\n", ret);
		/* XXX: It may be a signal interrupt, in this case we may
		 * want to startover (becareful of evts count then):
		 * if (ret == EINTR)
		 *    goto start_over;
		 */
	} else if(ret > 0) {
		FOREACH_INPUT_FD(inp, rea) {
			if(((rea->r.fd.mode & GII_NERVE_FD_READ) &&
			    FD_ISSET(rea->r.fd.fd, &rfds)) ||
			   ((rea->r.fd.mode & GII_NERVE_FD_WRITE) &&
			    FD_ISSET(rea->r.fd.fd, &wfds))) {
				/* XXX: here we might want to do +=1,
				 * so that the same nerve can be used
				 * by different reaction, but then, it
				 * would be impossible to distinguish
				 * between them in giiCutNerve.
				 */
				*rea->nerve = 1;
				SOURCE_REACTOR(rea->src)->seen++;
				evts++;
			}
		}
	}
	
	/* XXX: Only check timers if select timeout? */
	evts += _check_timers(inp);
	
notify_sources:
	/* notify sources */
	FOREACH_SOURCE(src, inp) {
		if(SOURCE_REACTOR(rea->src)->seen) {
			/* Reactions can safely be
			 * registered/unregistered during this
			 * call. New sources can even be added to this
			 * input, However, the source cannot be closed
			 * immediatly as the result of this call.
			 * Probably we want to do src->flags |= POLLING;
			 * to detect potentially dangerous things,
			 * mark the requested action (e.g. close),
			 * and perform it at safe time.
			 */
			src->ops.poll(src);
			SOURCE_REACTOR(rea->src)->seen = 0;
			FOREACH_SOURCE_REACTION(src, rea)
				*rea->nerve = 0;
		}
	}
	
	return evts;
}


static int
_select_set_nerve(struct gii_source *src, union gii_nerve *nrv)
{
	switch(nrv->type) {
	case GII_NERVE_FD:
		return _watch_fd(src,nrv->any.nerve,nrv->fd.fd,nrv->fd.mode);
	case GII_NERVE_TIMER:
		return _watch_timer(src,nrv->any.nerve,nrv->timer.freq);
	default:
		DPRINT_CORE("! nerve type %i not supported.\n", nrv->type);
	}
	return GGI_ENOFUNC;
}

static int
_select_cut_nerve(struct gii_source *src, uint32_t *nrv)
{
	struct gii_reaction *rea;
	
	FOREACH_SOURCE_REACTION(src, rea)
		if(rea->nerve == nrv)
			break;
	
	if(rea == NULL)
		return GGI_ENOTFOUND;
	
	switch(rea->type) {
	case GII_NERVE_FD:
		REM_SOURCE_REACTION(src, rea);
		break;
	case GII_NERVE_TIMER:
		REM_INPUT_TIMER(src->impl.inp, rea);
		break;
	default:
		return GGI_EARGINVAL;
	}
	REM_SOURCE_REACTION(src, rea);
	free(rea);
	return GGI_OK;
}

static int
_select_bind(struct gii_source * src)
{
	struct gii_reactor_src * r;

	if ((r = calloc(1, sizeof(*r))) == NULL)
		return GGI_ENOMEM;
	
	src->impl.reactor = (void*)r;
	
	return GGI_OK;
}

static void
_select_unbind(struct gii_source * src)
{
	struct gii_reaction * rea;

	while((rea = FIRST_SOURCE_REACTION(src)))
		_select_cut_nerve(src, rea->nerve);

	free(src->impl.reactor);

	src->impl.reactor = NULL;
}

static int
_select_init(struct gii_input * inp)
{
	struct gii_reactor_inp * r;

	if ((r = calloc(1, sizeof(*r))) == NULL)
		return GGI_ENOMEM;

	inp->reactor = (void*)r;

	return GGI_OK;
}

static void
_select_exit(struct gii_input * inp)
{
	free(inp->reactor);
	inp->reactor = NULL;
}

static struct gii_reactor select_reactor = {
	&_select_init,
	&_select_exit,
	&_select_bind,
	&_select_unbind,
	&_select_poll,
	&_select_cut_nerve,
	&_select_set_nerve
};

struct gii_reactor *
_giiInitReactor()
{
	DPRINT("_giiReactorInit()\n");
	
	DPRINT("- using reactor \"select\" at %p\n", &select_reactor);
	
	return &select_reactor;
}

void
_giiExitReactor(struct gii_reactor * reactor)
{
	DPRINT("_giiReactorExit(reactor=%p)\n");
}
