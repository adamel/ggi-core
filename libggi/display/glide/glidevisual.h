/* ---------------------------------------------------------------------------
** Copyright (C) 1997, Jon Taylor <taylorj@ecs.csus.edu>
** ------------------------------------------------------------------------
** This program is free software; you can redistribute it and/or modify
** it under the terms of the GNU Library General Public License as 
** published by the Free Software Foundation; either version 2, or 
** (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU Library General Public License for more details.
**
** You should have received a copy of the GNU Library General Public 
** License along with this program; see the file COPYING.LGPL.  
** If not, write to the Free Software Foundation, 675 Mass Ave, 
** Cambridge, MA 02139, USA.
** ------------------------------------------------------------------------
*/

#include <glide.h>
#include <ggi/internal/ggi-dl.h>

#define GLIDE_PRIV(vis) ((struct glide_hooks *)LIBGGI_PRIVATE(vis))

#define VTSWITCH_VT_FD(vis)	(GLIDE_PRIV(vis)->kbd_fd)
#define VTSWITCH_PRIV(vis)	(GLIDE_PRIV(vis)->vt_priv)
#define KEYBOARD_FD(vis)	(GLIDE_PRIV(vis)->kbd_fd)
#define KEYBOARD_PRIV(vis)	(GLIDE_PRIV(vis)->kbd_priv)
#define MOUSE_FD(vis)		(GLIDE_PRIV(vis)->mouse_fd)
#define MOUSE_PRIV(vis)		(GLIDE_PRIV(vis)->mouse_priv)

struct glide_hooks
{
	GrVertex   fgvertex;
	GrVertex   bgvertex;
	GrLfbSrcFmt_t src_format;
	GrBuffer_t readbuf;
	GrBuffer_t writebuf;
	FxI32 bytes_per_pixel;
	int kbd_fd;
	void *kbd_priv;
	void *mouse_priv;
	void *vt_priv;
	int mouse_fd;
	int setmodesuccess;
	char *mousetype;
};

extern void _GGIfreedbs(ggi_visual *vis);

/* Linux_common routines */

extern int  vtswitch_open(ggi_visual *vis);
extern void vtswitch_close(ggi_visual *vis);

extern int  keyboard_init(ggi_visual *vis);
extern void keyboard_exit(ggi_visual *vis);
extern void keyboard_handle_data(ggi_visual *vis);

extern int  mouse_init(ggi_visual *vis, char *typename);
extern void mouse_exit(ggi_visual *vis);
extern void mouse_handle_data(ggi_visual *vis);
