/* $Id$
******************************************************************************

   Display-multi: events

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>

#include "multi_defs.h"


/* !!! FIXME such that we receive events from *all* sub-targets, not
 * just the head one.
 */

ggi_event_mask GGI_multi_eventpoll(ggi_visual_t vis, ggi_event_mask mask,
			    struct timeval *t)
{
	MultiHook *mm = LIBGGI_PRIVATE(vis);

	return ggiEventPoll(mm->vis_list->vis, mask, t);
}

int GGI_multi_eventread(ggi_visual_t vis, ggi_event *ev, ggi_event_mask mask)
{
	MultiHook *mm = LIBGGI_PRIVATE(vis);

	return ggiEventRead(mm->vis_list->vis, ev, mask);
}
