/* $Id$
***************************************************************************

   LibGGI - kgicon specific overrides for fbcon
   API header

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

#include <unistd.h>
#include <sys/mman.h>

#include <ggi/internal/ggi-dl.h>
#include <kgi/kgi.h>

struct ggiarg_genkgi {
	int fd;
};

struct genkgi_priv {
	int     fd;
	ggi_gc *mapped_gc;
	ggifunc_drawline   *drawline;
	ggifunc_drawbox    *drawbox;
	ggifunc_copybox    *copybox;
	ggifunc_fillscreen *fillscreen;
};

extern int _ggi_genkgi_prividx;

#define GENKGI_PRIV(vis) ((struct genkgi_priv*)LIBGGI_DRVPRIV(vis,_ggi_genkgi_prividx))

ggifunc_drawline	GGI_genkgi_drawline;
ggifunc_drawbox		GGI_genkgi_drawbox;
ggifunc_copybox		GGI_genkgi_copybox;
ggifunc_fillscreen	GGI_genkgi_fillscreen;
