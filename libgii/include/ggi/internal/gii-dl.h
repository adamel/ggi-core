/* $Id$
***************************************************************************

   LibGII semi-internals. Are exported, but for source-use only.
 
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

#ifndef _GGI_INTERNAL_SOURCE_H
#define _GGI_INTERNAL_SOURCE_H

#include <ggi/internal/gii.h>

/* Internal API calls
 */

void			_giiEventBlank(gii_event *ev);
int			_giiEvQueueAdd(gii_input *inp, gii_event *ev);
struct gii_input	*_giiInputAlloc(void);

#endif /* _GGI_INTERNAL_SOURCE_H */
