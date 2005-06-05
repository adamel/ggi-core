/* $Id$
******************************************************************************

   LibGII implementation specific headers

   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]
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

#define _GII_INTERNAL

/* hidden to modules, unless some specific really internal modules
 * requires this to mess with gii internals.
 */
#define STRUCT_GII_SOURCE_INTERNAL                                           \
	struct gii_input            *inp;    /* parent                    */ \
	GG_LIST_ENTRY(gii_source)   sources; /* siblings                  */ \
	gg_scope                    scope;   /* where is the module codes */ \
        GG_LIST_HEAD(, gii_device)  devs;    /* devices                   */


#include <ggi/gg.h>
#include <ggi/gg-queue.h>
#include <ggi/gii3.h>
#include <ggi/gii-module.h>

#define GII_MAXSOURCES  0x7fffff00
#define GII_MAXDEVICES	256

#define GII_DEVICEMASK	0x000000ff
#define GII_SOURCEMASK	0xffffff00

#define GII_SAMESOURCE(a,b) ((a&GII_SOURCEMASK)==(b&GII_SOURCEMASK))

#define GII_QUEUE_SIZE      8192
#define GII_Q_THRESHOLD     (GII_QUEUE_SIZE - (int)sizeof(gii_event) - 1)

extern void _giiInitBuiltins(void);
extern void _giiExitBuiltins(void);

/* The threshold the point where events wrap back to the start of the
 * buffer.  Events are stored in the buffer in whole; they do not get
 * split in half at the end of the buffer.  Instead, the event that
 * crosses the threshold will physically be the last, and the next event
 * has offset 0 in the buffer.
 *
 * Corollary: head is always <= Q_THRESHOLD.
 */

struct gii_ev_queue {
	int count;	/* number of events in the buffer */
	int head;	/* offset into buf[] where next event is put */
	int tail;	/* offset into buf[] of last event */
	uint8 buf[GII_QUEUE_SIZE];
};


struct gii_ev_queue_set {
	gii_event_mask	     seen;
	struct gii_ev_queue  *queues[evLast];
	void		     *mutex;
};

struct gii_input {
	
	void                    *mutex;
	struct gii_ev_queue_set	*queue;
	gii_event_mask           eventmask;
	GG_LIST_HEAD(, gii_source) sources;
};

struct gii_device {
	uint32                      origin;
	gii_cmddata_getdevinfo      *devinfo;
	gii_cmddata_getvalinfo      *valinfo;
	GG_LIST_ENTRY(gii_device)   devs;
};

#define FOREACH_SOURCE(var, inp) GG_LIST_FOREACH(var,&inp->sources,sources)
#define ADD_SOURCE(var, inp) GG_LIST_INSERT_HEAD(&inp->sources,var,sources)
#define REM_SOURCE(var, inp) GG_LIST_REMOVE(var,sources)

#define FOREACH_DEVICE(var, src) GG_LIST_FOREACH(var, &src->devs, devs)
#define ADD_DEVICE(var, src) GG_LIST_INSERT_HEAD(&src->devs,var, devs)
#define REM_DEVICE(var, src) GG_LIST_REMOVE(var,devs)
