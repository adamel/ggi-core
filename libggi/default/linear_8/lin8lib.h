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

ggifunc_setreadframe	GGI_default_setreadframe;
ggifunc_setwriteframe	GGI_default_setwriteframe;

ggifunc_putc		GGI_lin8_putc;

ggifunc_drawpixel_nc	GGI_lin8_drawpixel_nc;
ggifunc_drawpixel	GGI_lin8_drawpixel;
ggifunc_putpixel_nc	GGI_lin8_putpixel_nc;
ggifunc_putpixel	GGI_lin8_putpixel;
ggifunc_getpixel	GGI_lin8_getpixel;

ggifunc_drawhline_nc	GGI_lin8_drawhline_nc;
ggifunc_drawhline	GGI_lin8_drawhline;
ggifunc_puthline	GGI_lin8_puthline;
ggifunc_gethline	GGI_lin8_gethline;

ggifunc_drawvline_nc	GGI_lin8_drawvline_nc;
ggifunc_drawvline	GGI_lin8_drawvline;
ggifunc_putvline	GGI_lin8_putvline;
ggifunc_getvline	GGI_lin8_getvline;

ggifunc_drawline	GGI_lin8_drawline;
ggifunc_copybox		GGI_lin8_copybox;
