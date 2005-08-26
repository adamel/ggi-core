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

/*
 *  This header defines the module API for gii for input/filter module
 *  writers.
 */

__BEGIN_DECLS



#ifndef __WIN32__
#define HANDLE int
#endif

/*  Input module might want those
 */
/* GIIAPIVAR uint32_t _giiDebug; */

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

/*  A source is something that will generate gii events from lowlevel
 *  system events. It is implemented by an gii input module.
 */
struct gii_source;

/*  Module hook.
 */
typedef int(giifunc_src_init) (struct gii_source *, const char *, const char *, void *);

/*  Callback prototypes for source operation.
 */
typedef int(giifunc_src_close)  (struct gii_source *);
typedef void(giifunc_src_poll)   (struct gii_source *);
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

  /* XXX decide later what to do with this...
	giifunc_src_getmask *getmask;
	giifunc_src_setmask *setmask;
  */
};

struct gii_source {
	
	/**  A source as seen by modules.                    ***/
	
	/** These must not be changed by the module itself. **/
	
	uint32_t              origin;   /* set by libgii, do not change */
	gii_event_mask        mask;     /* currently set event mask     */
	int                   flags;    /* will be checked after init, it
					   must not be changed afterwards */
	
	const char            *driver;
	const char            *version;
	
	/** This can safely change anytime. **/
	void                  *priv;    /* source private data          */
	struct gii_source_ops ops;
	
	/** The rest is implementation specific. **/
	
#ifdef _GII_INTERNAL
	struct gii_source_internal impl;
#endif
};

/*  These functions are used to add/remove logical devices on a source.
 */
GIIAPIFUNC uint32_t giiAddDevice(struct gii_source *,
				 struct gii_cmddata_devinfo *,
				 struct gii_cmddata_valinfo *);

GIIAPIFUNC int      giiDelDevice(struct gii_source *, uint32_t);

/*  This function is used by a source to queue an event.
 */
GIIAPIFUNC int    giiPostEvent(struct gii_source *, gii_event *);

/*
************************************************************************
**  Lowlevel event registration
************************************************************************
*/

#define GII_NERVE_COMMOM_DATA  \
	int	  type;		/* type of this nerve		*/\
	uint32_t *nerve;       	/* for notification		*/

struct gii_nerve_any {
	GII_NERVE_COMMOM_DATA
};


/*
**  Events based on FD being ready for reading(/writing?)
*/
#define GII_NERVE_FD     0
struct gii_nerve_fd {
	
	GII_NERVE_COMMOM_DATA
	
	int fd;

#define GII_NERVE_FD_READ    0x1
#define GII_NERVE_FD_WRITE   0x2
#define GII_NERVE_FD_EXCEPT  0x4
	int mode;
};
#define GII_NERVE_PREPARE_FD(nrv, _addr, _fd, _mode) do { \
	        nrv->any.type = GII_NERVE_FD;      \
		nrv->any.nerve = _addr;            \
		nrv->fd.fd = _fd;                  \
		nrv->fd.mode = _mode;              \
        } while(0)

#define GII_NERVE_PREPARE_FD_READ(nrv, addr, fd) \
         GII_NERVE_PREPARE_FD(nrv, addr, fd, GII_NERVE_FD_READ)

/*
**  Events based on timer being ready exhausted. This reaction is one-shot.
*/
#define GII_NERVE_TIMER  1
struct gii_nerve_timer {
	
	GII_NERVE_COMMOM_DATA

	unsigned int delay;
};
#define GII_NERVE_PREPARE_TIMER(nrv, addr, delay) do { \
	        nrv->any.type = GII_NERVE_TIME;        \
		nrv->any.nerve = addr;                 \
		nrv->timer.delay = delay;              \
        } while(0)

/*
**  Events based on win32 HANDLE.
*/
#define GII_NERVE_HANDLE 2
struct gii_nerve_handle {
	
	GII_NERVE_COMMOM_DATA
	
	HANDLE handle;
};
#define GII_NERVE_PREPARE_HANDLE(nrv, addr, handle) do { \
	        nrv->any.type = GII_NERVE_HANDLE;        \
		nrv->any.nerve = addr;                   \
		nrv->handle.handle = handle;             \
        } while(0)


/*
**  Events that might be generated by polling the source at regular
**  interval.  This allow libgii to handle in a efficient way the case
**  where lots of input are polled, but the poll does not need to be
**  very accurate.  It avoids to have all sources define their own
**  timer.  In this case the frequency is simply an indication that
**  tells libgii how often the source must be polled: 0 means fast, 1
**  means normal, 2 means slow.  Of course this is all relative...
*/
#define GII_NERVE_INTERVAL 3
#define GII_NERVE_PREPARE_INTERVAL(nrv, addr, freq) do { \
	        (nrv)->any.type = GII_NERVE_INTERVAL;          \
		(nrv)->any.nerve = addr;                   \
		(nrv)->timer.delay = freq;                 \
        } while(0)


#define GII_NERVE_LAST 4
/*
**  All events
*/
union gii_nerve {
	int    type;
	struct gii_nerve_any    any;
	struct gii_nerve_fd     fd;
	struct gii_nerve_timer  timer;
	struct gii_nerve_handle handle;
};


/*  This function tell libgii what lowlevel event might result in an
 *  gii event. The gii_nerve.any.nerve must be a pointer to a valid
 *  memory location that libgii will alter to notify the source that
 *  the corresponding lowlevel event has occured.
 */
GIIAPIFUNC int giiSetNerve(struct gii_source *, union gii_nerve *);

/*  Tell libgii to ignore the correponding lowlevel event.
 *  The second arg must be the address specified in the corresponding
 *  gii_nerve.any.nerve
 */
GIIAPIFUNC int giiCutNerve(struct gii_source *, uint32_t *);


__END_DECLS


#endif /*  _GGI__GII_MODULE_H  */
