/* $Id$
***************************************************************************

   Graphics library for GGI. Events handling.

   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Hartmut Niemann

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

#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "internal.h"

ggi_event_mask ggiEventPoll(ggi_visual *vis,ggi_event_mask mask,
			    struct timeval *t)
{
	return vis->opdisplay->eventpoll(vis,mask,t);
}

int ggiEventRead(ggi_visual *vis,ggi_event *ev,ggi_event_mask mask)
{
	return vis->opdisplay->eventread(vis,ev,mask);
}

int ggiSetEventMask(ggi_visual *vis, ggi_event_mask evm)
{
	return vis->opdisplay->seteventmask(vis, evm);
}

ggi_event_mask ggiGetEventMask(ggi_visual *vis)
{
	return vis->evmask;
}

int ggiKbhit(ggi_visual_t vis)
{
	struct timeval t={0,0};

	return (ggiEventPoll(vis, emKeyPress|emKeyRepeat, &t) != emZero);
}

int ggiGetc(ggi_visual_t vis)
{
	ggi_event ev;

	/* Block until we get a key. */
	ggiEventRead(vis, &ev, emKeyPress|emKeyRepeat);

	return ev.key.sym;
}
