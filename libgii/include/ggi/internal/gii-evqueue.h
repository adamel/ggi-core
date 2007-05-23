/* $Id$
******************************************************************************

   LibGII inputs
   
   Copyright (C) 2007 Eric Faurot	[eric.faurot@gmail.com]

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

#ifndef _GGI_INTERNAL_GII_EVQUEUE_H
#define _GGI_INTERNAL_GII_EVQUEUE_H

#include <ggi/gii-events.h>

struct gii_evqueue;


struct gii_evqueue* _giiEvQueueNew(void);

void _giiEvQueueDel(struct gii_evqueue *q);

int _giiEvQueuePush(struct gii_evqueue*, gii_event*);

int _giiEvQueuePickFirst(struct gii_evqueue*, gii_event*, gii_event_mask);

int _giiEvQueueCount(struct gii_evqueue*, gii_event_mask);

gii_event_mask _giiEvQueueMask(struct gii_evqueue*, gii_event_mask);

int _giiEvQueueDrop(struct gii_evqueue*, gii_event_mask);


#endif /*  _GGI_INTERNAL_GII_EVQUEUE_H  */
