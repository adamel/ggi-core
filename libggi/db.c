/* 
 *  Graphics library for GGI. DirectBuffer
 *
 *  Copyright (C) 1998 Marcus Sundberg  [marcus@ggi-project.org]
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
 *	Revision 1.12  1998/08/23 14:21:11  marcus
 *	Added some LIBGGI_ASSERT checks.
 *	
 *	Revision 1.11  1998/08/21 12:29:26  marcus
 *	Fixed some bugs, added descriptions for internal functions.
 *	Changed _ggi_db_add_buffer to return the position of the added buffer
 *	instead of the total number of buffers.
 *	
 *	Revision 1.10  1998/08/15 15:14:52  steve
 *	Changed ggiDBGetBuffer() to take a bufnum starting at 0 instead of 1.
 *	
 *	Revision 1.9  1998/08/13 19:48:45  marcus
 *	Changed ggi_frame -> int
 *	
 *	Revision 1.8  1998/08/13 05:00:58  steve
 *	Calls to _ggi_realloc() were not multipled by sizeof(ggi_directbuffer *)!
 *	DirectBuffer was not freed by _ggi_db_del_buffer().  Fixed.
 *	
 *	Revision 1.7  1998/08/11 12:04:56  ajapted
 *	Overhauled the visual structure for [drw]_frame_num and [rw]_frame, and
 *	LIBGGI_CUR{READ,WRITE} handling.  Added support for ggi{Get,Set}
 *	{Display,Read,Write}Frame functions, but no target handles more than 1
 *	frame yet.  Added the ggiGetOrigin function to complement ggiSetOrigin.
 *	Added the internal function "seteventmask" which now gets passed on like
 *	"setflags" does.  Updated fbdev target to handle all the new changes and
 *	to implement the "ggiGetAPI" function.
 *	
 *	Revision 1.6  1998/08/10 01:49:40  marcus
 *	Continued adding the new DirectBuffer and pixelformat scheme.
 *	Changed email-addresses to @ggi-project.org ones
 *	Changed LIBGGI_* environment variables to GGI_*
 *	Removed LIBGGI_FB_LINEAR, added LIBGGI_CURREAD and LIBGGI_CURWRITE
 *	and made the default libs use those.
 *	Added _ggi_calloc() and _ggi_realloc()
 *	General cleanups
 *	
 *	Revision 1.5  1998/08/08 17:10:20  marcus
 *	General cleanup of structures.
 *	
 *	Revision 1.4  1998/08/08 11:48:19  marcus
 *	Added new DirectBuffer scheme and ggi_pixelformat
 *	Removed all messing with ggi_gc from the generic driverlibs,
 *	 it should be done in the targets.
 *	Removed many static/global variables from driverlibs.
 *	Misc cleanups.
 *	Check libggi/TODO file for info about what still has to be done.
 *	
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

#include <stdlib.h>
#include "internal.h"

/* Internal functions */

/* _ggi_db_get_new
   Returns a pointer to a newly allocated ggi_directbuffer structure.
*/
ggi_directbuffer *_ggi_db_get_new(void)
{
	ggi_directbuffer *db = _ggi_malloc(sizeof(ggi_directbuffer));
	
	db->frame = 0;
	db->type = GGI_DB_NORMAL;
	db->read = db->write = NULL;
	db->page_size = 0;
	
	return db;
}


/* _ggi_db_add_buffer
   Adds a buffer at the end of the list.
   Returns the position of the buffer (starting with 0).
*/
int _ggi_db_add_buffer(ggi_db_list *dbl, ggi_directbuffer *buf)
{
	LIBGGI_ASSERT(dbl == NULL, "_ggi_db_add_buffer: list is NULL");
	LIBGGI_ASSERT(dbl == NULL, "_ggi_db_add_buffer: buffer is NULL");

	dbl->num++;
	dbl->bufs = _ggi_realloc(dbl->bufs, sizeof(ggi_directbuffer *) * dbl->num);
	dbl->bufs[dbl->num-1] = buf;

	return dbl->num-1;
}


/* _ggi_db_del_buffer
   Deletes the buffer at position idx from the list.
   Returns the number of buffers left in the list.
*/
int _ggi_db_del_buffer(ggi_db_list *dbl, int idx)
{
	LIBGGI_ASSERT(dbl == NULL, "_ggi_db_del_buffer: list is NULL");
	LIBGGI_ASSERT(dbl->num <= 0, "_ggi_db_del_buffer: called for empty list");

	dbl->num--;
	free(dbl->bufs[idx]);
	memcpy(dbl->bufs+idx, dbl->bufs+idx+1, (dbl->num-idx)*sizeof(ggi_directbuffer));
	if (dbl->num == 0) {
		free(dbl->bufs);
		dbl->bufs = NULL;
	} else {
		dbl->bufs = _ggi_realloc(dbl->bufs, sizeof(ggi_directbuffer *) * dbl->num);
	}
	
	return dbl->num;
}

/* _ggi_db_move_buffer
   Moves the buffer at position idx in src to the end of dst.
   Returns the position of the buffer in dst.
*/
int _ggi_db_move_buffer(ggi_db_list *dst, ggi_db_list *src, int idx)
{
	int pos = _ggi_db_add_buffer(dst, src->bufs[idx]);
	_ggi_db_del_buffer(src, idx);

	return pos;
}


ggi_directbuffer *_ggi_db_find_frame(ggi_visual *vis, int frameno)
{
	int i;

	for (i=0; i < LIBGGI_APPLIST(vis)->num; i++) {
		ggi_directbuffer *cur = LIBGGI_APPBUFS(vis)[i];

		if ((cur->type & GGI_DB_NORMAL) && (cur->frame == frameno)) {
			return cur;
		}
	}

	for (i=0; i < LIBGGI_PRIVLIST(vis)->num; i++) {
		ggi_directbuffer *cur = LIBGGI_PRIVBUFS(vis)[i];

		if ((cur->type & GGI_DB_NORMAL) && (cur->frame == frameno)) {
			return cur;
		}
	}

	return NULL;  /* not found */
}


/************** DirectBuffer calls ****************/

int  ggiDBGetNumBuffers(ggi_visual *vis)
{
	return LIBGGI_APPLIST(vis)->num;
}

const ggi_directbuffer *ggiDBGetBuffer(ggi_visual *vis, int bufnum)
{
	if (bufnum >= 0 && bufnum < LIBGGI_APPLIST(vis)->num)
		return LIBGGI_APPLIST(vis)->bufs[bufnum];
	return NULL;
}
