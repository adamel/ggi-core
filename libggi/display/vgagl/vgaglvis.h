/* $Id$
***************************************************************************

   SVGAlib target vgagl helper

   Copyright (C) 1998 Marcus Sundberg   [marcus@ggi-project.org]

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

#include <vga.h>
#include <vgagl.h>

/* Prototypes
 */
 
ggifunc_drawpixel_nc	GGI_vgagl_drawpixel_nc;
ggifunc_drawpixel	GGI_vgagl_drawpixel;
ggifunc_putpixel_nc	GGI_vgagl_putpixel_nc;
ggifunc_putpixel	GGI_vgagl_putpixel;
ggifunc_getpixel	GGI_vgagl_getpixel;
ggifunc_drawhline_nc	GGI_vgagl_drawhline_nc;
ggifunc_drawhline	GGI_vgagl_drawhline;
ggifunc_gethline	GGI_vgagl_gethline;
ggifunc_puthline	GGI_vgagl_puthline;
ggifunc_drawvline_nc	GGI_vgagl_drawvline_nc;
ggifunc_drawvline	GGI_vgagl_drawvline;
ggifunc_getvline	GGI_vgagl_getvline;
ggifunc_putvline	GGI_vgagl_putvline;
ggifunc_drawbox		GGI_vgagl_drawbox;
ggifunc_putbox		GGI_vgagl_putbox;
ggifunc_getbox		GGI_vgagl_getbox;
ggifunc_fillscreen	GGI_vgagl_fillscreen;
