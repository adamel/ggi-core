/* $Id$
******************************************************************************

   Graphics library for GGI. Events handling.

   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Hartmut Niemann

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

#include <ggi/internal/internal.h>

ggi_event_mask ggiEventPoll(ggi_visual *vis,ggi_event_mask mask,
			    struct timeval *t)
{
	/* FIXME - when all targets are converted - remove the branch */
	if (vis->input) return giiEventPoll(vis->input,mask,t);
	return vis->opdisplay->eventpoll(vis,mask,t);
}

int ggiEventRead(ggi_visual *vis,ggi_event *ev,ggi_event_mask mask)
{
	if (vis->input) return giiEventRead(vis->input,ev,mask);
	return vis->opdisplay->eventread(vis,ev,mask);
}

int ggiSetEventMask(ggi_visual *vis, ggi_event_mask evm)
{
	if (vis->input) return giiSetEventMask(vis->input,evm);
	return vis->opdisplay->seteventmask(vis, evm);
}

ggi_event_mask ggiGetEventMask(ggi_visual *vis)
{
	if (vis->input) return giiGetEventMask(vis->input);
	return vis->evmask;
}

int     ggiGetSelectFdset(ggi_visual *vis, fd_set *readfds,int *haspolled)
{
	/* We have a GII-Style target. Nice. */
	if (vis->input) return giiGetSelectFdset(vis->input,readfds,haspolled);

	/* We haven't one. */
	FD_ZERO(readfds);	/* Clear the table*/
	if (haspolled) *haspolled=1;	/* Assume polled operation */
	if (vis->select_fd) { 	/* Have a select_fd */

		FD_SET(vis->select_fd,readfds); /* Set it */
		return vis->select_fd+1;	/* Highest FD+1 ... */
	}

	return 0;	/* No select_fd. Polled only. */
}

/* This can also be used to query the vis->input member.
 */
gii_input_t ggiJoinInputs(ggi_visual *vis, gii_input_t inp)
{
	if (vis->input == NULL) {
		return (vis->input = inp);
	}
	return (vis->input = giiJoinInputs(vis->input, inp));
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
