/* $Id$
******************************************************************************

   Graphics library for GGI.

   Copyright (C) 1997 Jim Ursetto	[murasaki@ggi-project.org]
   Copyright (C) 1999 Marcus Sundberg	[marcus@ggi-project.org]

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

#include "lin4rlib.h"

int GGIdlinit(ggi_visual *vis,const char *version,void *argptr)
{
	/* Color mapping 
	 */
	vis->opcolor->packcolors	= GGI_lin4r_packcolors;
	vis->opcolor->unpackpixels	= GGI_lin4r_unpackpixels;

	/* Frame handling
	 */

	vis->opdraw->setreadframe	= _ggi_default_setreadframe;
	vis->opdraw->setwriteframe	= _ggi_default_setwriteframe;
	
	/* Generic drawing
	 */
	if (vis->needidleaccel) {
		vis->opdraw->drawpixel_nc	= GGI_lin4r_drawpixel_nca;
		vis->opdraw->drawpixel		= GGI_lin4r_drawpixela;
		vis->opdraw->putpixel_nc	= GGI_lin4r_putpixel_nca;
		vis->opdraw->putpixel		= GGI_lin4r_putpixela;
		vis->opdraw->getpixel		= GGI_lin4r_getpixela;
	} else {
		vis->opdraw->drawpixel_nc	= GGI_lin4r_drawpixel_nc;
		vis->opdraw->drawpixel		= GGI_lin4r_drawpixel;
		vis->opdraw->putpixel_nc	= GGI_lin4r_putpixel_nc;
		vis->opdraw->putpixel		= GGI_lin4r_putpixel;
		vis->opdraw->getpixel		= GGI_lin4r_getpixel;
	}

	vis->opdraw->drawhline_nc	= GGI_lin4r_drawhline_nc;
	vis->opdraw->drawhline		= GGI_lin4r_drawhline;
	vis->opdraw->puthline		= GGI_lin4r_puthline;
	vis->opdraw->gethline		= GGI_lin4r_gethline;

	vis->opdraw->drawvline_nc	= GGI_lin4r_drawvline_nc;
	vis->opdraw->drawvline		= GGI_lin4r_drawvline;
	vis->opdraw->putvline		= GGI_lin4r_putvline;
	vis->opdraw->getvline		= GGI_lin4r_getvline;

//	vis->opdraw->copybox		= GGI_lin4r_copybox;

	return GGI_DL_OPCOLOR|GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return 0;
}

#include <ggi/internal/ggidlinit.h>
