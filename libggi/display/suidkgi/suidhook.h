/* $Id$
***************************************************************************

   Display-SUID: definitions

   Copyright (C) 1995,1998 Andreas Beck   [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan      [jmcc@ggi-project.org]
   Copyright (C) 1998 Andrew Apted        [andrew@ggi-project.org]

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

#ifndef _DISPLAY_SUIDKGI_H
#define _DISPLAY_SUIDKGI_H

#include <ggi/internal/ggi-dl.h>


typedef struct suid_hook
{
	int is_up;
	int dev_mem;

	int vt_fd;
	void *vt_priv;
	
	size_t	mmap_length;

	/* ... */

} suid_hook;

extern int _suidtarget_dev_mem;	/* Required as global for the KGI module */

#define SUIDHOOK(vis)  ((suid_hook *) LIBGGI_PRIVATE(vis))

#define VTSWITCH_VT_FD(vis)  (SUIDHOOK(vis)->vt_fd)
#define VTSWITCH_PRIV(vis)   (SUIDHOOK(vis)->vt_priv)


/* Linux_common routines */

int  vtswitch_open(ggi_visual *vis);
void vtswitch_close(ggi_visual *vis);


/* Internal stuff */

int GGIdlcleanup(ggi_visual *vis);
int graph_ioctl(unsigned int cmd, ...);


/* LibGGI API implementation */

ggifunc_getmode		GGI_suidkgi_getmode;
ggifunc_setmode		GGI_suidkgi_setmode;
ggifunc_checkmode	GGI_suidkgi_checkmode;
ggifunc_resetmode	GGI_suidkgi_resetmode;
ggifunc_getapi		GGI_suidkgi_getapi;
ggifunc_flush		GGI_suidkgi_flush;
ggifunc_setflags	GGI_suidkgi_setflags;
ggifunc_kgicommand	GGI_suidkgi_kgicommand;
		
ggifunc_setpalvec	GGI_suidkgi_setpalvec;
ggifunc_setorigin	GGI_suidkgi_setorigin;
ggifunc_setdisplayframe	GGI_suidkgi_setdisplayframe;


#endif /* _DISPLAY_SUIDKGI_H */
