/* $Id$
***************************************************************************

   TELE target.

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

#ifndef _LIBGGI_DISPLAY_TELE_TELEHOOK_H
#define _LIBGGI_DISPLAY_TELE_TELEHOOK_H

#include "libtele.h"

#include <ggi/internal/ggi-dl.h>


typedef struct tele_hook
{
	TeleClient *client;

	int connected;
	int mode_up;
	
	TeleEvent *wait_event;

	long wait_type;
	long wait_sequence;

} TeleHook;

#define TELE_PRIV(vis)  ((TeleHook *) LIBGGI_PRIVATE(vis))


#define TELE_HANDLE_SHUTDOWN  \
	do {  \
		fprintf(stderr, "display-tele: Server GONE !\n");  \
		exit(2);  \
	} while(0)


/* internal functions */

extern int GGIresetmode(ggi_visual *vis);

extern int tele_receive_reply(ggi_visual *vis, TeleEvent *ev,
				long type, long seq);


#endif /* _LIBGGI_DISPLAY_TELE_TELEHOOK_H */
