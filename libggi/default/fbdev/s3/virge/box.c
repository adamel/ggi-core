/* $Id$
******************************************************************************

   LibGGI - ViRGE accelleration for fbdev target

   Copyright (C) 1999 Jos Hulzink	[josh@stack.nl]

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

struct kgi_box box;

#include "virge.h"


int GGI_virge_drawbox(ggi_visual *vis, int x, int y, int w, int h)
{
  struct kgi_box box={x,y,w,h};
  return ioctl (fd, ACCEL_DRAWBOX,&box);
}


int GGI_virge_fillscreen(ggi_visual *vis)
{ 
  return ioctl (fd, ACCEL_FILLSCREEN);
}