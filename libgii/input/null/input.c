/* $Id$
***************************************************************************

   Input-null: all-in-one-file.
   
   This is a driver for the "null" device. It never generates any event 
   itself. However it might be useful for things that demand to be handed
   a gii_input_t.
   
   Copyright (C) 1998 Andreas Beck      [becka@ggi-project.org]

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

#include <stdlib.h>

#include <ggi/internal/gii-dl.h>

int GIIdlinit(gii_input *inp,const char *args,void *argptr)
{
	DPRINT_MISC("input-null starting. (args=%s,argptr=%p)\n",args,argptr);
	inp->targetcan=emAll;		/* This should actually be 0. */
	inp->GIIseteventmask(inp,emAll);
	inp->maxfd=0;			/* We poll - ouch ! */
	DPRINT_MISC("input-null fully up\n");

	return 0;
}
