/* ------------------------------------------------------------------------ 
 *	text.c  :  Part of the MonoText target of GGI
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * ------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include <ggi/libggi.h>

#include "ggi-dl.h"
#include "internal.h"
#include "debug.h"

#include "monotext.h"

#undef putc


int GGIputc(ggi_visual *vis, int x, int y, char c)
{
	MonotextHook *fh = VIS_PRIVATE(vis);

	ggiSetGCForeground(fh->parent, VIS_GC_FGCOLOR(vis) & 7);
	ggiSetGCBackground(fh->parent, VIS_GC_BGCOLOR(vis) & 7);

	return ggiPutc(fh->parent, x, y, c);
}

int GGIputs(ggi_visual *vis, int x, int y, const char *str)
{
	MonotextHook *fh = VIS_PRIVATE(vis);

	ggiSetGCForeground(fh->parent, VIS_GC_FGCOLOR(vis) & 7);
	ggiSetGCBackground(fh->parent, VIS_GC_BGCOLOR(vis) & 7);

	return ggiPuts(fh->parent, x, y, str);
}
