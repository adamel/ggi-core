/* $Id$
******************************************************************************

   SVGAlib target: pixel stubs

   Copyright (C) 1998 Marcus Sundberg   [marcus@ggi-project.org]
   Copyright (C) 1997 Jason McMullan    [jmcc@ggi-project.org]
   Copyright (C) 1995 Andreas Beck      [becka@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/svgalib.h>

/*******************************/
/* draw/get/put a single pixel */
/*******************************/

int GGI_svga_drawpixel(ggi_visual *vis,int x,int y)
{
	/* This already clips right. */
	CHECKXY(vis,x,y);
	
	vga_setcolor(vis->gc->fg_color);
	vga_drawpixel(x,y);

	return 0;
}

int GGI_svga_drawpixel_nc(ggi_visual *vis,int x,int y)
{
	vga_setcolor(vis->gc->fg_color);
	vga_drawpixel(x,y);

	return 0;
}

int GGI_svga_putpixel_nc(ggi_visual *vis,int x,int y,ggi_uint col)
{ 
	vga_setcolor(col);
	vga_drawpixel(x,y);

	return 0;
}

int GGI_svga_putpixel(ggi_visual *vis,int x,int y,ggi_uint col)
{ 
	CHECKXY(vis,x,y);

	vga_setcolor(col);
	vga_drawpixel(x,y);

	return 0;
}

int GGI_svga_getpixel(ggi_visual *vis,int x,int y,ggi_uint *pixel)
{ 
	*pixel=vga_getpixel(x,y);

	return 0;
}
