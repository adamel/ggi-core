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

#ifndef _DISPLAY_SUB_H
#define _DISPLAY_SUB_H

#include "SubVisual.h"
#include <ggi/internal/ggi-dl.h>


/**************************************************
 **
 **  sub private defines
 **
 **************************************************/


#ifndef NULL
#define NULL  ((void *) 0L)
#endif

#ifndef MIN
#define MIN(a, b)  ((a) < (b) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a, b)  ((a) > (b) ? (a) : (b))
#endif

#ifndef ABS
#define ABS(n)  (((n) < 0) ? -(n) : (n))
#endif

ggifunc_checkmode	GGI_sub_checkmode;
ggifunc_copybox		GGI_sub_copybox;
ggifunc_crossblit	GGI_sub_crossblit;
ggifunc_drawbox		GGI_sub_drawbox;
ggifunc_drawhline	GGI_sub_drawhline;
ggifunc_drawline	GGI_sub_drawline;
ggifunc_drawpixel	GGI_sub_drawpixel;
ggifunc_drawvline	GGI_sub_drawvline;
ggifunc_eventpoll	GGI_sub_eventpoll;
ggifunc_eventread	GGI_sub_eventread;
ggifunc_fillscreen	GGI_sub_fillscreen;
ggifunc_flush		GGI_sub_flush;
ggifunc_getapi		GGI_sub_getapi;
ggifunc_getbox		GGI_sub_getbox;
ggifunc_getgamma	GGI_sub_getgamma;
ggifunc_getgammamap	GGI_sub_getgammamap;
ggifunc_gethline	GGI_sub_gethline;
ggifunc_getmode		GGI_sub_getmode;
ggifunc_getpalvec	GGI_sub_getpalvec;
ggifunc_getpixel	GGI_sub_getpixel;
ggifunc_getvline	GGI_sub_getvline;
ggifunc_mapcolor	GGI_sub_mapcolor;
ggifunc_putbox		GGI_sub_putbox;
ggifunc_putc		GGI_sub_putc;
ggifunc_puthline	GGI_sub_puthline;
ggifunc_putpixel	GGI_sub_putpixel;
ggifunc_puts		GGI_sub_puts;
ggifunc_putvline	GGI_sub_putvline;
ggifunc_setflags	GGI_sub_setflags;
ggifunc_setgamma	GGI_sub_setgamma;
ggifunc_setgammamap	GGI_sub_setgammamap;
ggifunc_setmode		GGI_sub_setmode;
ggifunc_setorigin	GGI_sub_setorigin;
ggifunc_setpalvec	GGI_sub_setpalvec;
ggifunc_unmappixel	GGI_sub_unmappixel;

#endif  /* _DISPLAY_SUB_H */
