/* ------------------------------------------------------------------------
 *	telehook.h
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
 *
 *	This program is free software; you can redistribute it and/or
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
