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
#include "ggi-dl.h"
#include "../mansync/mansync.h"

#define GLIDE_PRIV(vis) ((struct glide_hooks *)LIBGGI_PRIVATE(vis))

#define MANSYNC_init(vis)   GLIDE_PRIV(vis)->opmansync->init(vis)
#define MANSYNC_deinit(vis) GLIDE_PRIV(vis)->opmansync->deinit(vis)
#define MANSYNC_start(vis)  GLIDE_PRIV(vis)->opmansync->start(vis)
#define MANSYNC_stop(vis)   GLIDE_PRIV(vis)->opmansync->stop(vis)
#define MANSYNC_ignore(vis) GLIDE_PRIV(vis)->opmansync->ignore(vis)
#define MANSYNC_cont(vis)   GLIDE_PRIV(vis)->opmansync->cont(vis)

struct glide_hooks
{
	GrBuffer_t buffer;
	FxU32 x_start, y_start, width, height;
	GrLfbSrcFmt_t src_format;
	FxI32 stride_in_bytes;
	void *data;
	void *kbd_priv;
	void *mouse_priv;
	int flushlock;
	int mouse_fd;
	int need_redraw;
	_ggi_opmansync *opmansync;
};
