/* $Id$
******************************************************************************

   LibGGI - kgicon specific overrides for fbcon
   drawline

   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]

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

#include "genkgi.h"


int GGI_genkgi_drawline(ggi_visual *vis, int x, int y, int x2, int y2)
{
	if (1) {
#ifndef GENKGI_USE_PPBUF
		struct kgi_line arg;
		arg.x = x;
		arg.y = y + vis->w_frame_num*LIBGGI_VIRTY(vis);
		arg.x2 = x2;
		arg.y2 = y2 + vis->w_frame_num*LIBGGI_VIRTY(vis);
		
		if (fbdev_doioctl(vis, (int)ACCEL_DRAWLINE, &arg) == 0) {
			return GGI_OK;
		}
#endif
#ifdef GENKGI_USE_PPBUF
		struct kgi_line *linetemp;
		
		/* If this command would run us over the page boundary,
		 * flush the current page first.
		 */
		if ((kgiu32)(GENKGI_PRIV(vis)->kgicommand_ptr + 4 + 4 + sizeof(struct kgi_line)) >
		    ((kgiu32)(GENKGI_PRIV(vis)->kgicommand_ptr + 4096) & 0xfffff000))
		{
			GGI_genkgi_flush(vis, 0, 0, 0, 0, 0);
		}
		
		linetemp = (struct kgi_line *)(GENKGI_PRIV(vis)->kgicommand_ptr + 4);
		*((kgiu32 *)GENKGI_PRIV(vis)->kgicommand_ptr) = (kgiu32)ACCEL_DRAWLINE;
		
		linetemp->x = x;
		linetemp->y = y;
		linetemp->x2 = x2;
		linetemp->y2 = y2;
		
		GENKGI_PRIV(vis)->kgicommand_ptr += sizeof(struct kgi_line) + 4;
		
		if (!(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))
		  GGI_genkgi_flush(vis, 0, 0, 0, 0, 0);
		
		fprintf(stderr, "ppbuf line() succeeded!\n");
		
		return GGI_OK;
#endif
		
		vis->opdraw->drawline = GENKGI_PRIV(vis)->drawline;
	}

	return GENKGI_PRIV(vis)->drawline(vis, x, y, x2, y2);
}
