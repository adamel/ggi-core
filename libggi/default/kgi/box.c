/* $Id$
******************************************************************************

   LibGGI - kgicon specific overrides for fbcon
   drawbox, fillscreen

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

#include <ggi/default/genkgi.h>


int GGI_genkgi_drawbox(ggi_visual *vis, int x, int y, int w, int h)
{
	GGIDPRINT_DRAW("GGI_genkgi_drawbox() called\n");
	if (1) 
	{
#ifndef GENKGI_USE_PPBUF
		struct kgi_box arg;
		arg.x = x;
		arg.y = y + vis->w_frame_num*LIBGGI_VIRTY(vis);
		arg.w = w;
		arg.h = h;
		
		if (fbdev_doioctl(vis, (int)ACCEL_DRAWBOX, &arg)
		    == 0) {
			GGIDPRINT_DRAW("GGI_genkgi_drawbox() success!\n");
			return GGI_OK;
		}
#endif
#ifdef GENKGI_USE_PPBUF
		struct kgi_box *boxtemp;
		
		/* If this command would run us over the page boundary,
		 * flush the current page first.
		 */
		if ((kgiu32)(GENKGI_PRIV(vis)->kgicommand_ptr + 4 + 4 + sizeof(struct kgi_box)) >
		    ((kgiu32)(GENKGI_PRIV(vis)->kgicommand_ptr + getpagesize()) & 0xfffff000))
		{
			GGI_genkgi_flush(vis, 0, 0, 0, 0, 0);
		}

		boxtemp = (struct kgi_box *)(GENKGI_PRIV(vis)->kgicommand_ptr + 4);
		*((kgiu32 *)GENKGI_PRIV(vis)->kgicommand_ptr) = (kgiu32)ACCEL_DRAWBOX;
		
		boxtemp->x = x;
		boxtemp->y = y;
		boxtemp->w = w;
		boxtemp->h = h;
		
		GENKGI_PRIV(vis)->kgicommand_ptr += sizeof(struct kgi_box) + 4;
		
		if (!(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))
		  GGI_genkgi_flush(vis, 0, 0, 0, 0, 0);
		
		GGIDPRINT_DRAW("GGI_genkgi_drawbox() success!\n");
		return GGI_OK;
#endif
		
		vis->opdraw->drawbox = GENKGI_PRIV(vis)->drawbox;
	}

	return GENKGI_PRIV(vis)->drawbox(vis, x, y, w, h);
}


int GGI_genkgi_fillscreen(ggi_visual *vis)
{
	if (fbdev_doioctl(vis, (int)ACCEL_FILLSCREEN, NULL) != 0) { 
		vis->opdraw->fillscreen = GENKGI_PRIV(vis)->fillscreen;
		return vis->opdraw->fillscreen(vis);
	}

	return GGI_OK;
}
