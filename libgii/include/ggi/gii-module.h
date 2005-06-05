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

#ifndef _GII_INTERNAL
#define STRUCT_GII_SOURCE_INTERNAL
#endif

__BEGIN_DECLS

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
typedef int(giifunc_src_init)(struct gii_source *, const char *, void *);

/*  Callback prototypes for source operation.
 */
typedef int(giifunc_src)(struct gii_source *);
typedef int(giifunc_src_event)(struct gii_source *, gii_event *);

typedef gii_event_mask(giifunc_src_getmask)(struct gii_source *);
typedef gii_event_mask(giifunc_src_setmask)(struct gii_source *,
					    gii_event_mask);

struct gii_source_ops {
	giifunc_src         *close;   /* close that source            */
	giifunc_src         *poll;    /* try to generate events       */
	giifunc_src_event   *filter;  /* filter event                 */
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
	
	/** This can safely change anytime. **/
	void                  *priv;    /* source private data          */
	struct gii_source_ops ops;
	
	/** This is implementation specific, thus hidden. **/
	STRUCT_GII_SOURCE_INTERNAL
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

/*  These functions tell libgii what lowlevel events might
 *  result in an gii event. The return value must be given
 *  to the giiCancelPoll function to unset the corresponding
 *  lowlevel event.
 */

GIIAPIFUNC int giiPollOnFD(struct gii_source *, int, int);
GIIAPIFUNC int giiPollOnSignal(struct gii_source *,  int);
GIIAPIFUNC int giiPollOnTimeout(struct gii_source *, int);
GIIAPIFUNC int giiPollOnHandle(struct gii_source *,  HANDLE);

GIIAPIFUNC int giiCancelPoll(struct gii_source *, int);

__END_DECLS

#endif /*  _GGI__GII_MODULE_H  */
