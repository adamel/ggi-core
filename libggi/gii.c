/* $Id$
***************************************************************************

   Graphics library for GGI. General Input Interface.

   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.
  
   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.
  
   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

***************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <sys/types.h>
#include <sys/time.h>
#include <unistd.h>

#define GII_DLINIT_SYM		GII_SYMPREFIX##"GGIdlinit"
#define GII_DLCLEANUP_SYM	GII_SYMPREFIX##"GGIdlcleanup" 

#define GII_VERSIONCODE		0x00000001
#define GII_COMPATIBLE_MASK	0xffffff00

#include <ggi/internal/gii.h>

#include "display/common/parse-target.inc"

/* Internal standard handlers
 */

static int _GIIstdseteventmask(struct gii_input *vis, ggi_event_mask evm)
{
	vis->curreventmask=evm;return 0;
}

static ggi_event_mask _GIIstdgeteventmask(struct gii_input *vis)
{
	return vis->curreventmask;
}

static int _GIIstdgetselectfd(struct gii_input *vis, fd_set *readfds)
{
	int x;
	for (x=0;x<vis->maxfd;x++)
		if (FD_ISSET(x,&(vis->fdset)))
			FD_SET(x,readfds);
	return vis->maxfd;
}

int  giiInit(void);
int  giiExit(void);

extern ggi_dlhandle *_ggiLoadDL(const char *filename, int type);

struct gii_input *    giiOpen(const char *input,...)
{
	struct gii_input *ret;
	va_list	drivers;
	char target[1024];
	char *cp;
	const char *fname;
	int err;
	static int giiorigincount=0;

	if ((ret=malloc(sizeof(gii_input)))==NULL) return ret;

	ret->version=GII_VERSIONCODE;
	/* ret->mutex; ??? */
	ret->next=ret->prev=ret;        /* Ring structure ... self<->self */

	giiorigincount+=0x100;
	/* Leave space for up to 256 subsystems ... */
	/* I don't think we will wrap around - will we ? */
	ret->origin=giiorigincount;

	ret->curreventmask=0;
	ret->maxfd=0;
	FD_ZERO(&(ret->fdset));

	ret->GIIeventpoll=NULL;
	ret->GIIeventread=NULL;
	ret->GIIseteventmask=_GIIstdseteventmask;
	ret->GIIgeteventmask=_GIIstdgeteventmask;
	ret->GIIgetselectfdset=_GIIstdgetselectfd;
	ret->GIIclose=NULL;

	va_start(drivers,input);

	for (;input!=NULL;input=va_arg(drivers,const char *)) {

		DPRINT_CORE("Loading input %s\n",input);

		if (_GGIparsetarget((char *)input,target,1024) == NULL) {
			continue;
		}
		cp=strchr(target, ':');

		if (cp != NULL) {
			*cp++ = 0;
		}

		DPRINT_LIBS("giiOpen adding (%p, \"%s\", \"%s\")\n",
		    ret, input, cp);
	
		fname=_ggiMatchConfig(input,cp);

		if (fname==NULL) {
			fprintf(stderr, "LibGGI: libggi.conf doesn't have an entry for: %s\n", input);
			free(ret);
			return NULL;
		}

		ret->dlhand=_ggiLoadDL(fname, GGI_DLTYPE_INTERNAL);
		DPRINT_LIBS("_ggiLoadDL returned %p\n", ret->dlhand);
		if (ret->dlhand==NULL)
		{
			free(ret);
			return NULL;
		}
	
		err=ret->dlhand->init((void *)ret,cp);	/* Yeah - I know ... FIXME ! */
		DPRINT_LIBS("%d=dlh->init(%p,\"%s\") - %s %s\n",err,ret,cp,input,fname);
		if (err & GGI_DL_ERROR) {
			free(ret->dlhand);
			free(ret);
			return NULL;
		}
	}
	return ret;
}

int	giiClose(struct gii_input *vis)
{
	struct gii_input *curr;
	int rc=-1;

	DPRINT_LIBS("giiClose called for %p.\n",vis);

	if (!(curr=vis)) return -1;
	do {
		if (curr->GIIclose)
			rc=curr->GIIclose(curr);
		curr=curr->next;
		/* FIXME ! dlclose ! */
		free(curr->dlhand);
		free(curr->prev);
	} while(curr!=vis);	/* looped through once. */
	return rc;
}

int	giiGetSelectFdset(gii_input *vis, fd_set *readfds)
{
	struct gii_input *curr;
	fd_set	hlpfd;
	int x,xx,max;
	
	DPRINT_LIBS("giiGetSelectFdset called for %p.\n",vis);
	FD_ZERO(readfds);max=0;

	if (!(curr=vis)) return 0;
	do {

		if (curr->GIIgetselectfdset)
		{
			xx=curr->GIIgetselectfdset(curr,&hlpfd);
			for (x=0;x<xx;x++)
				if (FD_ISSET(x,&hlpfd))
					FD_SET(x,readfds);
			if (xx>max) max=xx;
		}
		curr=curr->next;

	} while(curr!=vis);	/* looped through once. */
	return max;
}

struct gii_input *giiJoinInputs(struct gii_input *inp, struct gii_input *inp2)
{
	DPRINT_LIBS("giiJoinInputs called for %p and %p.\n",inp,inp2);

	inp2->prev->next=inp ->next;
	inp ->next->prev=inp2->prev;
	inp ->next=inp2;
	inp2->prev=inp;

	return inp;
}

static ggi_event_mask giiPollall(struct gii_input *inp,ggi_event_mask mask,int *haspolled,struct gii_input **actone)
{
	struct gii_input *curr;
	ggi_event_mask	max,xx;
	struct timeval t={0,0};
	
	DPRINT_LIBS("giiPollAll called for %p mask %08x.\n",inp,mask);
	if (haspolled) *haspolled=0;
	max=0;

	if (!(curr=inp)) return 0;
	do {
		if (curr->GIIeventpoll)
		{
			if (haspolled && curr->maxfd==0) *haspolled=1;
			xx=curr->GIIeventpoll(curr,mask,&t);
			if (actone && (xx&mask)) *actone=curr;
			max|=xx;
			/* Hmm - maybe we should break here ... */
		}
		curr=curr->next;

	} while(curr!=inp);	/* looped through once. */
	return max;
}

ggi_event_mask giiEventPoll(struct gii_input *inp,ggi_event_mask mask,struct timeval *t)
{
	fd_set	readset;
	int maxfd,haspolled;
	ggi_event_mask rc;

	rc=giiPollall(inp,mask,&haspolled,NULL);
	if (rc) return rc;	/* we have something ! */

	maxfd=giiGetSelectFdset(inp,&readset);

	if (!haspolled)	
	{
		if (maxfd<=0)	/* Nothing here at all ... */
			return 0;
		select(maxfd,&readset,NULL,NULL,t);
		/* Time is up or we have something ... return */
		/* FIXME - check the type and retry ... ! */
		return giiPollall(inp,mask,&haspolled,NULL);
	}
	/* We have polled drivers, so we have to split the select and
	   poll at regular intervals. FIXME ! do this :-) */
#define POLLINT 10000	/* Poll in 10ms intervals */
	while(1)
	{
		struct timeval tv;
		
		tv.tv_sec=0;tv.tv_usec=POLLINT;

		if (t && t->tv_sec==0 && t->tv_usec < tv.tv_usec) tv=*t;

		/* does that work if empty ? */
		select(maxfd,&readset,NULL,NULL,&tv);	

		/* Time is up or we have something ... return */
		/* FIXME - check the type and retry ... ! */
		rc=giiPollall(inp,mask,&haspolled,NULL);
		if (rc&mask) return rc;
		if (t)
		{
			if (t->tv_usec>=POLLINT) 
			{
				t->tv_usec-=POLLINT;
				if (t->tv_usec==0&&t->tv_sec==0) return rc;
			}
			else 
			{
				t->tv_usec+=1000000-POLLINT;
				if (t->tv_sec) t->tv_sec--;
				else return rc;
			}
		}
	}
	return 0;
}

int giiEventRead(struct gii_input *inp,ggi_event *ev,ggi_event_mask mask)
{
	giiEventPoll(inp,mask,NULL);
	giiPollall(inp,mask,NULL,&inp);

	if (inp->GIIeventread)
		return inp->GIIeventread(inp,ev,mask);
                
	return -1;	/* WHAT ? This shouldn't happen ! */
}

int giiSetEventMask(struct gii_input *vis, ggi_event_mask evm)
{
	struct gii_input *curr;
	int rc=-1;

	if (!(curr=vis)) return -1;
	do {
		if (curr->GIIseteventmask)
			rc=curr->GIIseteventmask(curr,evm);
		curr=curr->next;

	} while(curr!=vis);	/* looped through once. */
	return rc;
}

ggi_event_mask giiGetEventMask(struct gii_input *vis)
{
	struct gii_input *curr;
	ggi_event_mask	mask,hlp;

	mask=0;

	if (!(curr=vis)) return 0;
	do {

		if (curr->GIIgeteventmask)
		{
			hlp=vis->GIIgeteventmask(curr);
			mask|=hlp;
		}
		curr=curr->next;

	} while(curr!=vis);	/* looped through once. */
	return mask;
}
