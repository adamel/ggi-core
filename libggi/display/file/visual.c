/* 
    Display file : initialization

    Copyright (C) 1998 Andrew Apted  <andrew@ggi-project.org>

    If you do any modifications, I would like you to send diffs to me
    to allow for collecting a more and more complete set of drivers and
    to improve existing ones.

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

    --------------------------------------------------------------------

    $Id$
*/

#include <stdlib.h>
#include <string.h>

#include "ggi-dl.h"

#include "filehook.h"


extern int GGIresetmode(ggi_visual *vis);

int GGIdlinit(ggi_visual *vis, const char *args)
{
	FileHook *ff;
	
	LIBGGI_FD(vis) = -1;

	if (!args || !args[0]) {
		fprintf(stderr, "display-file: Missing filename.\n");
		return GGI_DL_ERROR;
	}

	DPRINT("display-file: coming up (filename='%s').\n", args);
	
	LIBGGI_PRIVATE(vis) = ff = _ggi_malloc(sizeof(FileHook));
	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	ff->filename = strdup(args);
	
	vis->opdisplay->getmode=GGIgetmode;
	vis->opdisplay->setmode=GGIsetmode;
	vis->opdisplay->getapi=GGIgetapi;
	vis->opdisplay->checkmode=GGIcheckmode;
	vis->opdisplay->setflags=GGIsetflags;
	
	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	FileHook *ff = FILE_PRIV(vis);

	DPRINT("display-file: going down.\n");
	
	GGIresetmode(vis);

	free(ff->filename);

	free(FILE_PRIV(vis));
	free(LIBGGI_GC(vis));

	return 0;
}

#include "ggidlinit.h"
