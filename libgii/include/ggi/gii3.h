/* $Id$
******************************************************************************

   LibGII API header file
   
   Copyright (C) 1998      Andreas Beck		[becka@ggi-project.org]
   Copyright (C) 1999-2000 Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2005      Eric Faurot		[eric.faurot@gmail.com]
   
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

#ifndef _GGI__GII_H
#define _GGI__GII_H

#include <ggi/gii-defs.h>
#include <ggi/gii-events.h>

__BEGIN_DECLS

typedef struct gg_stem *gii_input_t;

/* Enter and leave the library.
 */
GIIAPIFUNC int  giiInit(void);
GIIAPIFUNC int  giiExit(void);
GIIAPIFUNC void giiPanic(const char *format, ...);

/* Turn on thread safe operation
 */
GIIAPIFUNC int giiMTInit(void);

/* New interface
 */
GIIAPIFUNC gii_input_t giiInput(void);
GIIAPIFUNC int         giiAddSource(gii_input_t inp, const char *input,...);
GIIAPIFUNC int         giiDelSource(gii_input_t inp, uint32 origin);

/* Open a new Input - use input `NULL' for autoselect.
 */
GIIAPIFUNC gii_input_t giiOpen(const char *input);
GIIAPIFUNC int         giiClose(gii_input_t inp);

/* Input management
 */
GIIAPIFUNC int giiJoinInputs(gii_input_t inp, gii_input_t inp2);
GIIAPIFUNC int giiSplitInputs(gii_input_t inp, gii_input_t inp2,
			      uint32 origin, uint32 flags);

/* Event Handling
 */

GIIAPIFUNC gii_event_mask giiEventPoll(gii_input_t inp, gii_event_mask mask,
				       struct timeval *t);
GIIAPIFUNC int            giiEventRead(gii_input_t inp, gii_event *ev,
				       gii_event_mask mask);
GIIAPIFUNC int            giiEventsQueued(gii_input_t inp,
					  gii_event_mask mask);
GIIAPIFUNC int            giiEventSend(gii_input_t inp,
				       gii_event *ev);
GIIAPIFUNC int            giiSetEventMask(gii_input_t inp,
					  gii_event_mask evm);
GIIAPIFUNC gii_event_mask giiGetEventMask(gii_input_t inp);

#define                   giiAddEventMask(inp,mask)  \
	   giiSetEventMask((inp), giiGetEventMask((inp)) | (mask))
#define                   giiRemoveEventMask(inp,mask)  \
	   giiSetEventMask((inp), giiGetEventMask((inp)) & ~(mask))

/* Deviceinfo stuff
 */
GIIAPIFUNC int giiQueryDeviceInfo(gii_input_t inp,
				  uint32 origin,
				  gii_cmddata_getdevinfo *info);

GIIAPIFUNC int giiQueryValInfo(gii_input_t inp,
			       uint32 origin,
			       uint32 valnumber,
			       gii_cmddata_getvalinfo *info);

__END_DECLS

#endif /*  _GGI__GII_H  */
