/* $Id$
******************************************************************************

   LibGII API for input module writer
   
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

#ifndef _GGI__GII_MODULE_H
#define _GGI__GII_MODULE_H

#include <ggi/gii-defs.h>
#include <ggi/gii-events.h>

__BEGIN_DECLS

#ifndef __WIN32__
#define HANDLE int
#endif

/*  Input module might want those
 */
/* GIIAPIVAR uint32 _giiDebug; */

/*
************************************************************************
** General purpose functions
************************************************************************
*/

/*  Clears an event and timestamp it. This could actually be part
 *  of the main API.
 */
GIIAPIFUNC void giiEventBlank(gii_event *, size_t size);

/*
************************************************************************
**  Source definition and manipulation
************************************************************************
*/

/*  A source is something that will generate gii events from
 *  lowlevel system events. It is implemented by an gii input module.
 */
struct gii_source;

/*  Module hook.
 */
typedef int(giifunc_src_init) (struct gii_source *, const char *, const char *, void *);

/*  Callback prototypes for source operation.
 */
typedef int(giifunc_src_close)  (struct gii_source *);
typedef int(giifunc_src_poll)   (struct gii_source *);
typedef int(giifunc_src_filter) (struct gii_source *, gii_event *);
typedef int(giifunc_src_event)  (struct gii_source *, gii_event *);

typedef gii_event_mask(giifunc_src_getmask)(struct gii_source *);
typedef gii_event_mask(giifunc_src_setmask)(struct gii_source *,
					    gii_event_mask);

struct gii_source_ops {
	
	giifunc_src_close   *close;   /* close that source            */
	giifunc_src_poll    *poll;    /* try to generate events       */
	giifunc_src_filter  *filter;  /* filter event                 */
	giifunc_src_event   *event;   /* handle events sent to us     */
	
	giifunc_src_getmask *getmask;
	giifunc_src_setmask *setmask;
};

struct gii_source {
	
	/**  A source as seen by modules.                    ***/
	
	/** These must not be changed by the module itself. **/
	
	uint32                origin;   /* set by libgii, do not change */
	gii_event_mask        mask;     /* currently set event mask     */
	int                   flags;    /* will be checked after init, it
					   must not be changed afterwards */
	
	gii_event_mask        sourcecan; /* whatever the source can provide */
	/** This can safely change anytime. **/
	
	void                  *priv;    /* source private data          */
	struct gii_source_ops ops;
	
	/** The rest is implementation specific. **/
	
#ifdef _GII_INTERNAL
	struct gii_source_internal impl;
#endif
};

/*  These functions are used to add/remove logical devices.
 */
GIIAPIFUNC uint32 giiAddDevice(struct gii_source *,
			       gii_cmddata_getdevinfo *,
			       gii_cmddata_getvalinfo *);

GIIAPIFUNC int    giiDelDevice(struct gii_source *, uint32);

/*  This function is used by a source to queue an event.
 */
GIIAPIFUNC int    giiPushEvent(struct gii_source *, gii_event *);

/*
************************************************************************
**  Lowlevel event registration
************************************************************************
*/

/*  A nerve designates a registered reaction.
 */
#ifndef _GII_INTERNAL
typedef uint32 gii_nerve;
#endif

#define NERVE_EVENT_MASK 0x0f
#define NERVE_ERROR_MASK 0xf0

#define NERVE_EVENT(l) (l & NERVE_EVENT_MASK)
#define NERVE_ERROR(l) (l & NERVE_ERROR_MASK)

/*  These functions tell libgii what lowlevel events might result in
 *  an gii event. The nerve must be a pointer to a valid gii_nerve that
 *  libgii will alter to notify the source that the corresponding
 *  event has occured.
 *
 *  XXX consider changing these to a single API call:
 *
 *  giiAddNerve(struct gii_source *, gii_nerve *, struct gii_nerve_info*)
 */

#define GII_FD_READ    0x1
#define GII_FD_WRITE   0x2
#define GII_FD_EXCEPT  0x4
GIIAPIFUNC int giiWatchFD    (struct gii_source *, gii_nerve *, int, int);
GIIAPIFUNC int giiWatchTimer (struct gii_source *, gii_nerve *, unsigned int);
GIIAPIFUNC int giiWatchSignal(struct gii_source *, gii_nerve *, int);
GIIAPIFUNC int giiWatchHandle(struct gii_source *, gii_nerve *, HANDLE);

/*  Tell libgii to ignore the correponding lowlevel event.
 */
GIIAPIFUNC int giiCutNerve(struct gii_source *, gii_nerve *);

__END_DECLS

#endif /*  _GGI__GII_MODULE_H  */
