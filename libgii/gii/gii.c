/* $Id$
******************************************************************************

   Graphics library for GGI. General Input Interface.

   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1998 Jim Ursetto	[jim.ursetto@ggi-project.org]
   Copyright (C) 1998 Andrew Apted	[andrew.apted@ggi-project.org]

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

/* FIXME!!! Autoconf this */
#ifdef __linux__
#define HAVE_LINUXCOMPATIBLE_SELECT	1
#endif


#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#define GII_POLLINTERVAL 10000	/* Poll in 10ms intervals */

#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>

#define GII_VERSIONCODE		0x00000001
#define GII_COMPATIBLE_MASK	0xffffff00

#include <ggi/internal/gii.h>

/* 
 * ** Internal standard handlers **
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
 * ** EvQueue mechanisms **
 * 
 * These are intended for internal use only
 */

/* Check for presence of a queue for that event type. Set it up if not.
 * Returns the queue.
 */
static gii_ev_queue *_giiEvQueueSetup(gii_input *inp, int type)
{
	GIIDPRINT_EVENTS("_giiEvQueueSetup(%p,%d) called\n", inp, type);
	if (inp->queue->queues[type] == NULL) {
		gii_ev_queue *qp = malloc(sizeof(gii_ev_queue));
		memset(qp, 0, sizeof(gii_ev_queue));
		inp->queue->queues[type] = qp;
		GIIDPRINT_EVENTS("_giiEvQueueSetup alloced %p\n", qp);
	}
	
	return inp->queue->queues[type];
}

/* Destroy the queue for that input. Set pointer to NULL to catch late calls.
 */
static void _giiEvQueueDestroy(gii_input *inp)
{
	int queue;

	GIIDPRINT_EVENTS("_giiEvQueueDestroy(%p) called\n", inp);

	for (queue=0; queue < evLast; queue++) {
		GIIDPRINT_EVENTS("_giiEvQueueDestroy(%p) going %d %p,%p,%p\n", inp, queue,
				inp->queue->queues,inp->queue,
				inp->queue->queues[queue]);
		if (inp->queue->queues[queue])
			free(inp->queue->queues[queue]);
	}
	free(inp->queue);
	inp->queue=NULL;	/* Assure segfault ... */
	GIIDPRINT_EVENTS("_giiEvQueueDestroy(%p) done\n", inp);
}

/* Allocate the queue for that input. Individual queues are created on demand.
 */
static int _giiEvQueueAllocate(gii_input *inp)
{
	GIIDPRINT_EVENTS("_giiEvQueueAllocate(%p) called\n", inp);

	if (NULL==(inp->queue = (gii_ev_queue_set *) malloc(sizeof(gii_ev_queue_set))))
		return 1;

	/* O.K. - initialize it */
	memset(inp->queue, 0, sizeof(gii_ev_queue_set));

	return 0;
}

#if 0
/* Check which queues (from mask) have at least 1 event.
 */
static gii_event_mask _giiEvQueueSeen(gii_input *inp, gii_event_mask mask)
{
	GIIDPRINT_EVENTS("_giiEvQueueSeen(%p, 0x%x) called\n", inp, mask);
	return (inp->queue->seen & mask);
}
#endif

/* Release an event from the queue. Select the earliest one.
 * returns event-size. 0=fail.
 */
static int _giiEvQueueRelease(gii_input *inp, gii_event *ev,
			      gii_event_mask mask)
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
		struct gii_ev_queue *qp_tmp = inp->queue->queues[queue];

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
	
	/* Pull event out of queue.. */
	memcpy(ev, qp->buf + qp->tail, qp->buf[qp->tail]);

	qp->count--;
	qp->tail += ev->size;

	if (qp->tail > GII_Q_THRESHOLD) {
		qp->tail = 0;
	}
	if (qp->count == 0) {
		inp->queue->seen &= ~(1 << ev->any.type);
	}
	
	GIIDPRINT_EVENTS("_giiEvQueueRelease: Retrieved event type %d (0x%08x), size %d.\n", 
	       ev->any.type, 1 << ev->any.type, ev->size);

	return ev->size;
}

/* Set all queue entries to the queue. Used to join inputs.
 */
static void	_giiSetQueue(struct gii_input *inp,gii_ev_queue_set *set)
{
	struct gii_input *curr;

	GIIDPRINT_EVENTS("_giiSetQueue called for %p.\n",inp);

	if (!(curr=inp)) return;
	do {
		curr->queue=set;
		curr=curr->next;

	} while(curr!=inp);	/* looped through once. */
}

/*
 * ** These are externally callable by GII modules **
 */

void _giiEventBlank(gii_event *ev)
{
	memset(ev, 0, sizeof(gii_event));

	ev->any.error  = 0;
	ev->any.origin = GII_EV_ORIGIN_NONE;
	ev->any.target = GII_EV_TARGET_ALL;

	GII_EV_TIMESTAMP(ev);
}

/* Add an event. Return 0 on either success or unrecognized event type,
 * and return GGI_EEVOVERFLOW if the buffer is full
 */
int _giiEvQueueAdd(gii_input *inp, gii_event *ev)
{
	gii_ev_queue *qp;
	gii_event_mask evm = 1 << ev->any.type;
	int freespace;

	GIIDPRINT_EVENTS("_giiEvQueueAdd(%p, %p) called\n", inp, ev);

	/* Check if type is in range */
	if (ev->any.type >= evLast) {
		GIIDPRINT_EVENTS("_giiEvQueueAdd: bad type!\n");
		return 0;
	}
	
	qp = _giiEvQueueSetup(inp, ev->any.type);

	/* Enough free space ? */
	freespace=1;

	if (qp->head < qp->tail) {
		if ((qp->tail - qp->head - 1) < ev->size) {
			freespace=0;
		}	
	} else if (qp->head > qp->tail) {
		if ((qp->head + ev->size) > GII_Q_THRESHOLD) {
		
			/* Event crosses threshold, thus we need space
			 * at start of buffer to put head (tail may be
			 * at 0, but head == tail means an empty buffer).
			 */
			
			if (qp->tail == 0) {
				freespace=0;
			}
		}
	}

	if (! freespace) {
		GIIDPRINT_EVENTS("_giiEvQueueAdd: Queue overflow\n");
		/* FIXME ! Queue a CMD_EVENTLOST event here ! */
		return GGI_EEVOVERFLOW;
	}

	GIIDPRINT_EVENTS("_giiEvQueueAdd: Adding event type %d (0x%08x), size %d at pos %d.\n", 
		     ev->any.type, evm, ev->size, qp->count);

	/* Add the event, and mark that we've seen it.. */
	memcpy(qp->buf + qp->head, ev, ev->size);
	
	qp->count++;
	qp->head += ev->size;

	if (qp->head > GII_Q_THRESHOLD) {
		qp->head = 0;
	}
	
	inp->queue->seen |= evm;

	return 0;
}

static int giiorigincount=0x100;

/* allocate memory for an input descriptor and initialize it.
 * It also allocates an event queue.
 */
struct gii_input	*_giiInputAlloc(void)
{
	struct gii_input *ret;

	/* allocate memory for input descriptor.
	 */
	if (NULL==(ret=malloc(sizeof(gii_input)))) return ret;
	if (_giiEvQueueAllocate(ret))
	{ free(ret); return NULL; }

	ret->version=GII_VERSIONCODE;
	ret->dlhand=NULL;
	ret->origin=giiorigincount++;

	/* ret->mutex; ??? */

	ret->next=ret->prev=ret;        /* Ring structure ... self<->self */

	ret->curreventmask=0;	/* The target should set those. */
	ret->targetcan    =0;	/* If it doesn't, it is broken. */
	ret->flags=0;
	ret->maxfd=0;
	FD_ZERO(&(ret->fdset));

	ret->GIIeventpoll=NULL;
	ret->GIIsendevent=NULL;
	ret->GIIseteventmask=_GIIstdseteventmask;
	ret->GIIgeteventmask=_GIIstdgeteventmask;
	ret->GIIgetselectfdset=_GIIstdgetselectfd;
	ret->GIIclose=NULL;

	return ret;
}

/*
 * ** Opening/Closing/Joining of sources **
 */

struct gii_input *    giiOpen(const char *input,...)
{
	struct gii_input *ret;
	va_list	drivers;
	void *argptr;
	char target[1024];
	char *cp;
	int err;

	if (input == NULL) {
		input = getenv("GII_INPUT");
		if (input == NULL) {
			return NULL;
		}
		argptr = NULL;
	} else {
		va_start(drivers,input);
		argptr=va_arg(drivers,void *);
		va_end(drivers);
	}

	if (NULL==(ret=_giiInputAlloc())) return NULL;

	GIIDPRINT_CORE("Loading driver %s\n",input);

	/* Leave space for up to 256 subsystems ... */
	/* I don't think we will wrap around - will we ? */
	giiorigincount+=0x100;	/* Start at next boundary */
	giiorigincount&=~0x0ff;
	giiorigincount&=~GII_EV_ORIGIN_SENDEVENT;

	do {
		if (ggParseTarget((char *)input,target,1024) == NULL) {
			break;
		}

		if (strlen(target) == 0) {
			fprintf(stderr, "libgii: Missing input descriptor !\n");
			break;
		}

		cp=strchr(target, ':');

		if (cp != NULL) {
			*cp++ = 0;
		}

		GIIDPRINT_LIBS("giiOpen adding (%p, \"%s\", \"%s\")\n",
		    ret, target, cp);
	
		ret->dlhand=_giiLoadDL(target, NULL);
		GIIDPRINT_LIBS("_giiLoadDL returned %p\n", ret->dlhand);
		if (ret->dlhand==NULL)
		{
			free(ret->queue);
			free(ret);
			return NULL;
		}
	
		err=ret->dlhand->init((void *)ret,cp,argptr);
		GIIDPRINT_LIBS("%d=dlh->init(%p,\"%s\",%p) - %s\n",
			    err, ret, cp, argptr, target);
		if (err) {
			free(ret->queue);
			_giiCloseDL(ret->dlhand);
			free(ret->dlhand);
			free(ret);
			return NULL;
		}
		ret->dlhand->input = ret;
#if 0
		if ( (ret->flags&GII_FLAGS_HASPOLLED)==0 && ret->maxfd==0 ) {
			GIIDPRINT_LIBS("Inputlib %s is BROKEN. Neither polled nor select()able.\n",target);
			/* No, it is not /Marcus */
		}
#endif
	} while(0);

	return ret;
}

int	giiClose(struct gii_input *inp)
{
	struct gii_input *curr;
	int rc=-1;

	GIIDPRINT_LIBS("giiClose called for %p.\n",inp);

	if (!(curr=inp)) return -1;

	_giiEvQueueDestroy(inp);	/* This destroys _all_ queues ! */

	do {
		gii_dlhandle *dlh;
		curr->queue=NULL;	/* For better error catching. */

		if (curr->GIIclose) {
			rc = curr->GIIclose(curr);
		}
		dlh = curr->dlhand;
		while (dlh) {
			gii_dlhandle *tmp = dlh;
			_giiCloseDL(dlh);
			dlh = dlh->next;
			free(tmp);
		}
		curr = curr->next;
		free(curr->prev);
	} while(curr!=inp);	/* looped through once. */
	return rc;
}

/* Take two inputs and merge them together. For the program, this is as if
 * inp2 has been giiClosed() and inp has taken over all of its properties.
 */
struct gii_input *giiJoinInputs(struct gii_input *inp, struct gii_input *inp2)
{
	struct timeval tv={ 0,0 };
	 
	GIIDPRINT_EVENTS("giiJoinInputs called for %p and %p.\n",inp,inp2);

	if (!inp)  return inp2;
	if (!inp2) return inp;

	/* First propagate pending events from the second source to the
	   primary queue. */
	while(giiEventPoll(inp2,emAll,&tv))
	{
		gii_event ev;
		giiEventRead(inp2,&ev,emAll);
		_giiEvQueueAdd(inp,&ev);        /* Post it */
	}
	
	_giiEvQueueDestroy(inp2);	/* Destroy inp2 queue */
	_giiSetQueue(inp2,inp->queue);	/* Set inp queue instead */

	inp2->prev->next=inp ->next;
	inp ->next->prev=inp2->prev;
	inp ->next=inp2;
	inp2->prev=inp;

	return inp;
}

/*
 * ** Selection/polling/reading **
 */

int	giiGetSelectFdset(gii_input *inp, fd_set *readfds,int *haspolled)
{
	struct gii_input *curr;
	fd_set	hlpfd;
	int i,max;
	
	GIIDPRINT_EVENTS("giiGetSelectFdset called for %p.\n",inp);
	FD_ZERO(readfds);
	max = 0;
	if (haspolled) *haspolled = 0;

	if (!(curr=inp)) return 0;
	do {

		if (haspolled && (curr->flags&GII_FLAGS_HASPOLLED)) 
			*haspolled = 1;

		if (curr->GIIgetselectfdset)
		{
			int xx = curr->GIIgetselectfdset(curr,&hlpfd);

			for (i = 0; i < xx; i++)
				if (FD_ISSET(i,&hlpfd)) {
					GIIDPRINT_EVENTS("Found fd: %d in: %p\n",
						      i, curr);
					FD_SET(i,readfds);
				}
			if (xx > max) max=xx;
		}
		curr = curr->next;

	} while(curr != inp);	/* looped through once. */
	return max;
}

/* Tests all possible sources for events that match mask.
 * It returns a maks of all newly acquired events.
 */
static gii_event_mask giiPollall(struct gii_input *inp,gii_event_mask mask)
{
	struct gii_input *curr;
	gii_event_mask max = 0;
	
	GIIDPRINT_EVENTS("giiPollAll called for %p mask %08x.\n",inp,mask);

	if (!(curr=inp)) return 0;
	do {
		if ( (curr->curreventmask & mask) && curr->GIIeventpoll) {
			int ret;
			/* This is expected to do the following:
			 * 1. queue all pending events.
			 * 2. return the or-ed mask of all queued events
			 */
			ret = curr->GIIeventpoll(curr);
			max |= ret;
		}
		curr=curr->next;

	} while(curr!=inp);	/* looped through once. */
	return max;
}

gii_event_mask giiEventPoll(struct gii_input *inp,gii_event_mask mask,struct timeval *t)
{
#ifndef HAVE_LINUXCOMPATIBLE_SELECT
	struct timeval origtv;
#endif
	fd_set	readset;
	int maxfd,haspolled;
	gii_event_mask rc;

	/* Do we have something already queued ? */
	rc = mask & inp->queue->seen;
	if (rc) return rc;
	        
#ifndef HAVE_LINUXCOMPATIBLE_SELECT
	if (t && t->tv_usec != 0 && t->tv_sec != 0) {
		gettimeofday(&origtv, NULL);
	}
#endif

	/* Give the sources a try. rc is not used ... */
	giiPollall(inp,mask);

	/* Something queued now ? */
	rc = mask & inp->queue->seen;
	if (rc) return rc;

	/* Catch common case, avoid underflow and select() */
	if (t && t->tv_sec==0 && t->tv_usec==0) return 0;

	maxfd=giiGetSelectFdset(inp,&readset,&haspolled);

	if(!haspolled) { /* No polled drivers - good! So we just select() */
		if (maxfd<=0)	/* Nothing here at all ... */
			return 0;
		while(1) {
#ifdef HAVE_LINUXCOMPATIBLE_SELECT
			int selectret;
			while ((selectret = select(maxfd,&readset,NULL,NULL,t))
			       <= 0) {
				if (selectret == 0) {
					return 0; /* Time is up */
				}
				/* We had an error - continue polling */
			}
#else
			struct timeval new, tmptv, *ptmptv;
			do {
				if (t) {
					/* We need to use a copy ... */
					tmptv = *t;
					ptmptv = &tmptv;
				} else {
					ptmptv = NULL;
				}
				rc = select(maxfd, &readset, NULL, NULL,
					    ptmptv);
				if (t && t->tv_usec != 0 && t->tv_sec != 0) {
					gettimeofday(&new, NULL);
					t->tv_usec -=
						(new.tv_usec - origtv.tv_usec);
					t->tv_sec -=
						(new.tv_sec - origtv.tv_sec);
					if (t->tv_usec > 1000000) {
						t->tv_usec -= 1000000;
						t->tv_sec++;
					} else {
						if (t->tv_usec < 0) {
							t->tv_usec += 1000000;
							t->tv_sec--;
						}
						if (t->tv_sec < 0) {
						/* Time is up, set to zero */
							t->tv_sec = 0;
							t->tv_usec = 0;
							/* And return */
							return 0;
						}
					}
					origtv = new;
				}
			} while (rc < 0 /* Loop on errors */
				 && (t == NULL
				     || t->tv_sec > 0 || t->tv_sec > 0));
			if (rc == 0) return 0; /* Time is up */
#endif

			giiPollall(inp,mask);
			rc = mask & inp->queue->seen;
			if (rc) return rc;
			if (t && t->tv_sec == 0 && t->tv_usec == 0) {
				/* Time is up, no need to select() again */
				return 0;
			}
		}
	}

	/* We have polled drivers, so we have to split the select and
	   poll at regular intervals. */

	while(1)
	{
		struct timeval tv;
		
		tv.tv_sec=0;tv.tv_usec=GII_POLLINTERVAL;

		if (t && t->tv_sec==0 && t->tv_usec < tv.tv_usec) tv=*t;

		/* FIXME: We disregard the actual polling time ...
		 * FIXME !!! doesn't handle -EINTR
		 */
		select(maxfd,&readset,NULL,NULL,&tv);	

		/* Time is up or we have something ... */

		rc=giiPollall(inp,mask);
		rc = mask & inp->queue->seen;
		if (rc) return rc;

		if (t)
		{
			if (t->tv_usec>=GII_POLLINTERVAL) 
			{
				t->tv_usec-=GII_POLLINTERVAL;
				if (t->tv_usec==0&&t->tv_sec==0) return rc;
			}
			else 
			{
				t->tv_usec+=1000000-GII_POLLINTERVAL;
				if (t->tv_sec) t->tv_sec--;
				else return rc;
			}
		}
	}
	return 0;
}

int giiEventRead(struct gii_input *inp,gii_event *ev,gii_event_mask mask)
{
	giiEventPoll(inp,mask,NULL);
	return _giiEvQueueRelease(inp,ev,mask);
}

/*
 * ** Event Masks **
 */

int giiSetEventMask(struct gii_input *inp, gii_event_mask evm)
{
	struct gii_input *curr;
	int rc=-1;
	int i;

	/* Tell all the sources
	 */
	if (!(curr=inp)) return -1;
	do {
		if (curr->GIIseteventmask)
			rc=curr->GIIseteventmask(curr,evm);
		curr=curr->next;

	} while(curr!=inp);	/* looped through once. */

	GIIDPRINT_EVENTS("GIIseteventmask(%p, 0x%x) called\n", inp, evm);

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
	struct gii_input *curr;
	gii_event_mask	mask,hlp;

	mask=0;

	if (!(curr=inp)) return 0;
	do {
		if (curr->GIIgeteventmask)
		{
			hlp=curr->GIIgeteventmask(curr);
			mask|=hlp;
		}
		curr=curr->next;

	} while(curr!=inp);	/* looped through once. */
	return mask;
}

int giiEventSend(struct gii_input *inp, gii_event *event)
{
	struct gii_input *curr = inp;

	GII_EV_TIMESTAMP(event);

	LIBGII_APPASSERT(inp != NULL, "giiEventSend: inp is NULL");
	
	/* FIXME! We should alow this to be or-ed in */
	event->any.origin = GII_EV_ORIGIN_SENDEVENT;
	do {
		/* Notify all clients that care */
		if (curr->GIIsendevent) {
			if (event->any.target == GII_EV_TARGET_ALL) {
				curr->GIIsendevent(curr, event);
			} else if (event->any.target == curr->origin) {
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
