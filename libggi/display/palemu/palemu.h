/* $Id$
***************************************************************************

   Display-palemu: palette emulation on true color modes

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#ifndef _DISPLAY_PALEMU_H
#define _DISPLAY_PALEMU_H

#include <unistd.h>

#include <ggi/ggi.h>


/**************************************************
 **
 **  PalEmu private defines
 **
 **************************************************/


#ifndef NULL
#define NULL  ((void *) 0L)
#endif

#ifndef MIN
#define MIN(a, b)  ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b)  ((a) > (b) ? (a) : (b))
#endif

#ifndef ABS
#define ABS(n)  (((n) < 0) ? -(n) : (n))
#endif


#define UPDATE_MOD(ph, xx, yy, w, h)  \
	if ((xx) < ph->dirty_tl.x) ph->dirty_tl.x = (xx);  \
	if ((yy) < ph->dirty_tl.y) ph->dirty_tl.y = (yy);  \
	if ((xx)+(w) > ph->dirty_br.x) ph->dirty_br.x = (xx)+(w);  \
	if ((yy)+(h) > ph->dirty_br.y) ph->dirty_br.y = (yy)+(h);

#define UPDATE_SYNC  \
	do { if (! (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))  \
		ggiFlush(vis);  \
	} while (0)


/**************************************************** 
 **
 **  PalEmu private data
 **
 ****************************************************/


typedef struct palemu_hook
{
	ggi_visual_t parent;

	int flags;
	int parent_gt;

	/* framebuffer */

	void *fb_ptr;
	long  fb_size;
	
	/* color info */
	
	ggi_pixel *lookup;
	ggi_color *palette;

	ggi_float red_gamma;
	ggi_float green_gamma;
	ggi_float blue_gamma;

	/* 2D operations on memory buffer */

	struct ggi_visual_opdraw *mem_opdraw;

	ggi_coord dirty_tl;
	ggi_coord dirty_br;
	
	/* blitter function */

	void (* do_blit) (struct palemu_hook *ph, void *dest, 
			  void *src, int w);

} PalemuHook;


/****************************************************
 **
 **  PalEmu private functions
 **
 ****************************************************/
 
  
extern int palemuOpen(ggi_visual *vis);
extern int palemuClose(ggi_visual *vis);
extern int palemuTransfer(ggi_visual*vis, int x, int y, int w, int h);
extern int palemuFlush(ggi_visual*vis);
 

#endif  /* _DISPLAY_PALEMU_H */
