/* $Id$
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan [jmcc@ggi-project.org]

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

#include "lin24lib.h"


int GGIdlinit(ggi_visual *visual,const char *version,void *argptr)
{
	/* Frame handling
	 */

	visual->opdraw->setreadframe  = _ggi_default_setreadframe;
	visual->opdraw->setwriteframe = _ggi_default_setwriteframe;
	
	/* Generic drawing
	 */
	visual->opdraw->drawpixel_nc	= GGI_lin24_drawpixel_nc;
	visual->opdraw->drawpixel	= GGI_lin24_drawpixel;
	visual->opdraw->putpixel_nc	= GGI_lin24_putpixel_nc;
	visual->opdraw->putpixel	= GGI_lin24_putpixel;
	visual->opdraw->getpixel	= GGI_lin24_getpixel;

	visual->opdraw->drawhline_nc	= GGI_lin24_drawhline_nc;
	visual->opdraw->drawhline	= GGI_lin24_drawhline;
	visual->opdraw->puthline	= GGI_lin24_puthline;
	visual->opdraw->gethline	= GGI_lin24_gethline;

	visual->opdraw->drawvline_nc	= GGI_lin24_drawvline_nc;
	visual->opdraw->drawvline	= GGI_lin24_drawvline;
	visual->opdraw->putvline	= GGI_lin24_putvline;
	visual->opdraw->getvline	= GGI_lin24_getvline;

	visual->opdraw->drawbox		= GGI_lin24_drawbox;
	visual->opdraw->putbox		= GGI_lin24_putbox;
	visual->opdraw->copybox		= GGI_lin24_copybox;
	visual->opdraw->crossblit	= GGI_lin24_crossblit;

	return GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *visual)
{
	return 0;
}
		
#include <ggi/internal/ggidlinit.h>
