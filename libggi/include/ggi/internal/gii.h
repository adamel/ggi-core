/* $Id$
***************************************************************************

   LibGII internals
 
   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]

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

#ifndef _GGI_INTERNAL_GII_H
#define _GGI_INTERNAL_GII_H

#include <ggi/internal/internal.h>

typedef struct gii_input {
	unsigned int		version;
	ggi_mutex		mutex;        /* Lock when changing.. */
	struct gii_input *next,*prev;        /* Ring structure */

	ggi_dlhandle		*dlhand;	/* for closing */

	uint32			origin;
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

#include <ggi/gii.h>

#endif /* _GGI_INTERNAL_GII_H */
