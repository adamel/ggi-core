/* $Id$
***************************************************************************

   Display-file: definitions

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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


/* FILE FORMAT
   -----------

   FILE = header image.

   header = magic width height graphtype padsize [ palette ] padding.

   magic = 0x10 "GGIFILE".

   width, height, padsize = <high byte> <low byte>.

   graphtype = <scheme byte> <sub byte> <size byte> <depth byte>.

   palette = color...    // number of colors is (1<<depth)

   color = <red byte> <green byte> <blue byte>

   padding = zeros...  // number of zeros given by padsize

   image = bytes...


   NOTES
   -----

   The header is padded to be a multible of the stride.
*/

ggifunc_getmode		GGI_file_getmode;
ggifunc_setmode		GGI_file_setmode;
ggifunc_getapi		GGI_file_getapi;
ggifunc_checkmode	GGI_file_checkmode;
ggifunc_setflags	GGI_file_setflags;

ggifunc_setpalvec	GGI_file_setpalvec;

#define ROUND_UP_SIZE  4096   /* !!! FIXME: depends on page size */

typedef struct file_hook
{
	char *filename;

	int no_cols;

	int offset_pal;
	int offset_image;

	int    file_size;
	uint8 *file_mmap;

} FileHook;

#define FILE_PRIV(vis)	((FileHook *) LIBGGI_PRIVATE(vis))

