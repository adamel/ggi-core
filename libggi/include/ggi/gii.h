/*
 * LibGII API header file
 *
 *  Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 *
 * This can be used as a reference for implementation.
 *
 * You are kindly requested, not to create incompatible spring-offs of
 * LibGII. Please help us - the GGI-project - improve it instead.
 *
 */
              
#ifndef _GII_H_
#define _GII_H_

#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include <ggi/types.h>
#include <ggi/ggi.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */



/* The struct internally:
 */

#ifndef _BUILDING_LIBGGI
typedef void *gii_input_t;
#else
typedef struct gii_input {
	unsigned int		version;
	ggi_mutex		mutex;        /* Lock when changing.. */
	struct gii_input *next,*prev;        /* Ring structure */

	ggi_dlhandle		*dlhand;	/* for closing */

	int 			maxfd;
	fd_set			fdset;
	ggi_event_mask		curreventmask;

	ggi_event_mask		(*GIIeventpoll)(struct gii_input *vis,ggi_event_mask mask,struct timeval *t);
	int			(*GIIeventread)(struct gii_input *vis,ggi_event *ev,ggi_event_mask mask);
	int			(*GIIseteventmask)(struct gii_input *vis, ggi_event_mask evm);
	ggi_event_mask		(*GIIgeteventmask)(struct gii_input *vis);
	int			(*GIIgetselectfdset)(struct gii_input *vis, fd_set *readfds);
	int			(*GIIclose)(struct gii_input *vis);

	void 			*priv;
} gii_input;

typedef struct gii_input *gii_input_t;
#endif

/***********************************************************
 * Information that can be returned to user apps
 ***********************************************************/

/***************************************************************
 * libGII function definitions 
 ***************************************************************/

/* Enter and leave the library.
 */ 
int  giiInit(void);
int  giiExit(void);

/* Open a new Input - use input `NULL' for autoselect.
 */
gii_input_t	giiOpen(const char *input,...);
int		giiClose(gii_input_t vis);

/* Get info 
 */
int		giiGetSelectFdset(gii_input_t vis, fd_set *readfds);

/* Input management
 */

gii_input_t giiJoinInputs(gii_input_t inp, gii_input_t inp2);

/* Event Handling */

ggi_event_mask giiEventPoll(gii_input_t vis,ggi_event_mask mask,struct timeval *t);
int giiEventRead(gii_input_t vis,ggi_event *ev,ggi_event_mask mask);
int giiSetEventMask(gii_input_t vis, ggi_event_mask evm);
ggi_event_mask giiGetEventMask(gii_input_t vis);

#define giiAddEventMask(vis,mask)  \
		giiSetEventMask((vis), giiGetEventMask(vis) | (mask))
#define giiRemoveEventMask(vis,mask)  \
		giiSetEventMask((vis), giiGetEventMask(vis) & ~(mask))

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _GII_H_ */
