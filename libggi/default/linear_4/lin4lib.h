/* $Id$
***************************************************************************

   Generic drawing library

   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]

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

#include <ggi/internal/ggi-dl.h>

ggifunc_mapcolor	GGI_lin4_mapcolor;
ggifunc_unmappixel	GGI_lin4_unmappixel;
ggifunc_packcolors	GGI_lin4_packcolors;
ggifunc_unpackpixels	GGI_lin4_unpackpixels;

ggifunc_setreadframe	GGI_default_setreadframe;
ggifunc_setwriteframe	GGI_default_setwriteframe;
	
ggifunc_drawpixel_nc	GGI_lin4_drawpixel_nc;
ggifunc_drawpixel	GGI_lin4_drawpixel;
ggifunc_putpixel_nc	GGI_lin4_putpixel_nc;
ggifunc_putpixel	GGI_lin4_putpixel;
ggifunc_getpixel	GGI_lin4_getpixel;

ggifunc_drawhline_nc	GGI_lin4_drawhline_nc;
ggifunc_drawhline	GGI_lin4_drawhline;
ggifunc_puthline	GGI_lin4_puthline;
ggifunc_gethline	GGI_lin4_gethline;

ggifunc_drawvline_nc	GGI_lin4_drawvline_nc;
ggifunc_drawvline	GGI_lin4_drawvline;
ggifunc_putvline	GGI_lin4_putvline;
ggifunc_getvline	GGI_lin4_getvline;

ggifunc_copybox		GGI_lin4_copybox;
