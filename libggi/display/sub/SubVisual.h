/* $Id$
***************************************************************************

   Display-sub: subwindows in a parent visual

   Copyright (C) 1998 Andreas Beck    [becka@ggi-project.org]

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

typedef struct SubHooks { 
	ggi_visual	*parent;
	ggi_coord	position;
	ggi_coord	botright;
} SubHook;

/* prototypes
 */
 
ggifunc_getmode		GGI_sub_getmode;
ggifunc_setmode		GGI_sub_setmode;
ggifunc_checkmode	GGI_sub_checkmode;

ggifunc_flush		GGI_sub_flush;
ggifunc_getapi		GGI_sub_getapi;
ggifunc_setflags	GGI_sub_setflags;

ggifunc_eventpoll	GGI_sub_eventpoll;
ggifunc_eventread	GGI_sub_eventread;

ggifunc_fillscreen	GGI_sub_fillscreen;
ggifunc_setorigin	GGI_sub_setorigin;

ggifunc_putc		GGI_sub_putc;
ggifunc_puts		GGI_sub_puts;

ggifunc_drawpixel	GGI_sub_drawpixel;
ggifunc_putpixel	GGI_sub_putpixel;
ggifunc_getpixel	GGI_sub_getpixel;

ggifunc_drawhline	GGI_sub_drawhline;
ggifunc_puthline	GGI_sub_puthline;
ggifunc_gethline	GGI_sub_gethline;

ggifunc_drawvline	GGI_sub_drawvline;
ggifunc_putvline	GGI_sub_putvline;
ggifunc_getvline	GGI_sub_getvline;

ggifunc_drawbox		GGI_sub_drawbox;
ggifunc_putbox		GGI_sub_putbox;
ggifunc_getbox		GGI_sub_getbox;

ggifunc_drawline	GGI_sub_drawline;
ggifunc_copybox		GGI_sub_copybox;
ggifunc_crossblit	GGI_sub_crossblit;

ggifunc_getgamma	GGI_sub_getgamma;
ggifunc_setgamma	GGI_sub_setgamma;
ggifunc_getgammamap	GGI_sub_getgammamap;
ggifunc_setgammamap	GGI_sub_setgammamap;
ggifunc_mapcolor	GGI_sub_mapcolor;
ggifunc_unmappixel	GGI_sub_unmappixel;
ggifunc_setpalvec	GGI_sub_setpalvec;
ggifunc_getpalvec	GGI_sub_getpalvec;

