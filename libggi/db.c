/* 
 *  Graphics library for GGI. Mode management.
 *
 *  MODULE SYNOPSIS db.c :
 *  
 *  This module deal with parsing /etc/ggi/libggi.conf .
 *  It exports the following  user      functions:
 *  * int                    ggiDBGetBuffer(ggi_visual *vis, ggi_directbuffer_t *buf)
 *  * ggi_buffer_layout      ggiDBGetLayout(ggi_directbuffer_t buf)
 *  * ggi_pixellinearbuffer *ggiDBGetPLB   (ggi_directbuffer_t buf)
 *  It   does   not   export  extension functions.
 *  It   does   not   export  internal  functions.
 * 
 *
 *  Copyright (C) 1997 Andreas Beck - becka@sunserver1.rz.uni-duesseldorf.de
 *
 *  If you do any modifications, I would like you to send diffs to me
 *  to allow for collecting a more and more complete set of drivers and
 *  to improve existing ones.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * ---------------------------------------------------------------------
 *	
 *	$Log$
 *	Revision 1.3  1998/07/04 01:02:23  marcus
 *	Changed ggi.h -> types.h and libggi.h -> ggi.h
 *	
 *	Revision 1.2  1998/06/19 22:22:10  marcus
 *	Merged libggi.h + libggi_db.h -> libggi.h
 *	
 *	Revision 1.1.1.1  1998/06/06 21:11:46  ggidcvs
 *	Degas initial checkin
 *	
 *	Revision 1.1.1.1  1998/06/06 20:31:04  ggiscvs
 *	Degas initial checkin
 *
 *	Revision 1.1.1.1  1998/06/04 06:11:48  cvsggi
 *	Initial Degas checkin
 *
 *	Revision 1.3  1998/02/26 01:11:40  msundberg
 *	Changed return of ggiDBGetLayout from ggi_buffer_layout to
 *	enum ggi_buffer_layout.
 *	
 *	Revision 1.2  1997/11/15 01:13:16  willie
 *	Changed GPL to LGPL License
 *	
 *	Revision 1.1  1997/10/26 23:46:22  becka
 *	Restructured default visuals.
 *	Added some X keysyms
 *	Added some cards
 *	
 *
 * ---------------------------------------------------------------------
 */

#include "internal.h"
#include <ggi/ggi.h>

/************** DirectBuffer calls ****************/

int  ggiDBGetBuffer(ggi_visual *vis, ggi_directbuffer_t *buf)
{
	ggi_directbuffer *curbuf=vis->info.db;

	if (*buf==NULL) {
  		*buf=curbuf;
  		return 0;
  	}

  	while(curbuf)
  	{
		if (*buf==curbuf) {
			*buf=curbuf->next;
			return 0;
		}
		curbuf=curbuf->next;
  	}

	*buf=NULL;	/* Be kind even to simple-minded buggy apps. */
	return -EINVAL;
}

ggi_buffer_layout ggiDBGetLayout(ggi_directbuffer_t buf)
{
	return buf->layout;
}

ggi_pixellinearbuffer *ggiDBGetPLB(ggi_directbuffer_t buf)
{
	return &(buf->buffer.pixellinearbuffer);
}
