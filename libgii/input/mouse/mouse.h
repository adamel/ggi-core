/* $Id$
***************************************************************************

   Mouse inputlib header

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

#include <ggi/internal/gii-dl.h>

#define MAX_PACKET_BUF	128

typedef struct {
	char *names[8];				  /* Case insensitive names */
	int (*parser)(gii_input *, uint8 *, int); /* Parser function */
	int	 min_packet_len;
	uint8	*init_data;
	int	 init_len;
} parser_type;
	
typedef struct {
	int	(*parser)(gii_input *, uint8 *, int); /* Parser function */
	int	min_packet_len;
	int	fd;
	int	eof;	/* Non-zero when end-of-file has occured */
	
	uint32	button_state;
	uint32	parse_state;

	int		packet_len;
	uint8 		packet_buf[MAX_PACKET_BUF];
	gii_event_mask	sent;
} mouse_priv;

#define MOUSE_PRIV(inp)  ((mouse_priv *) inp->priv)

extern parser_type _gii_mouse_parsers[];

extern giifunc_eventpoll	GII_mouse_poll;
