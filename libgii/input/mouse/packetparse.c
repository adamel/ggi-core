/* $Id$
***************************************************************************

   Mouse packet parsing

   Copyright (C) 1998 Andrew Apted	[andrew@ggi-project.org]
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

#include "mouse.h"
#include <string.h>
#include <unistd.h>

/**
 **  Event dispatching routines
 **/

static void mouse_send_movement(gii_input *inp, int dx, int dy)
{
	gii_event ev;

	if (dx || dy) {

		ev.pmove.size   = sizeof(gii_pmove_event);
		ev.pmove.type   = evPtrRelative;
		ev.pmove.origin = inp->origin;
		ev.pmove.target = GII_EV_TARGET_ALL;

		GII_EV_TIMESTAMP(&ev);

		ev.pmove.x = dx;
		ev.pmove.y = dy;

		_giiEvQueueAdd(inp, &ev);

		MOUSE_PRIV(inp)->sent |= emPtrRelative;
	}
}

static void mouse_send_buttons(gii_input *inp, int buttons, int last)
{
	gii_event ev;

	int mask;
	int changed = buttons ^ last;

	
	/* change in button state ? */

	for (mask = 1; mask > 0; mask <<= 1)
	if (changed & mask) {

		int state = buttons & mask;

		ev.pbutton.size = sizeof(gii_pbutton_event);
		ev.pbutton.type = state ?
			evPtrButtonPress : evPtrButtonRelease;
		ev.pmove.origin = inp->origin;
		ev.pmove.target = GII_EV_TARGET_ALL;

		GII_EV_TIMESTAMP(&ev);

		ev.pbutton.button = mask;  /* !!! */

		_giiEvQueueAdd(inp, &ev);

		MOUSE_PRIV(inp)->sent |= (1 << ev.any.type);
	}
}


/*
***************************************************************************
 Null/Do nothing protocol
***************************************************************************
*/

static int parse_null(gii_input *inp, uint8 *buf, int len)
{
	return len;
}

/*
***************************************************************************
 Microsoft protocol
***************************************************************************
*/

static int parse_ms(gii_input *inp, uint8 *buf, int len)
{
	mouse_priv *mpriv = MOUSE_PRIV(inp);

	static int B_microsoft[16] =
	{	0x0, 0x2, 0x1, 0x3, 0x4, 0x6, 0x5, 0x7,
		0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7
	};

	int dx, dy, buttons;
	int hand = mpriv->left_hand ? 8 : 0;

	/* check header */

	if (((buf[0] & 0x40) != 0x40) || ((buf[1] & 0x40) != 0x00)) {

		DPRINT_EVENTS("Invalid microsoft packet\n");
		return 1;
	}

	buttons = B_microsoft[hand | ((buf[0] & 0x30) >> 4)];

	dx = (sint8) (((buf[0] & 0x03) << 6) | (buf[1] & 0x3f));
	dy = (sint8) (((buf[0] & 0x0c) << 4) | (buf[2] & 0x3f));

	mouse_send_movement(inp, dx, dy);
	mouse_send_buttons(inp, buttons, mpriv->button_state);

	mpriv->button_state = buttons;

	DPRINT_EVENTS("Got microsoft packet\n");

	return 3;
} 


/*
***************************************************************************
 MouseSystems protocol
***************************************************************************
*/

static int parse_msc(gii_input *inp, uint8 *buf, int len)
{
	static int B_mousesys[16] =
	{	0x0, 0x2, 0x4, 0x6, 0x1, 0x3, 0x5, 0x7,
		0x0, 0x1, 0x4, 0x5, 0x2, 0x3, 0x6, 0x7
	};

	mouse_priv *mpriv = MOUSE_PRIV(inp);

	int dx, dy, buttons;
	int hand = mpriv->left_hand ? 8 : 0;

	/* check header */

	if ((buf[0] & 0xf8) != 0x80) {

		DPRINT_EVENTS("Invalid mousesys packet\n");
		return 1;
	}

	buttons = B_mousesys[hand | (~buf[0] & 0x07)];

	dx =  (sint8) buf[1] + (sint8) buf[3];
	dy = -(sint8) buf[2] - (sint8) buf[4];

	mouse_send_movement(inp, dx, dy);
	mouse_send_buttons(inp, buttons, mpriv->button_state);

	mpriv->button_state = buttons;

	DPRINT_EVENTS("Got mousesys packet\n");

	return 5;
}


/*
***************************************************************************
 Logitech protocol
***************************************************************************
*/

static int parse_logi(gii_input *inp, uint8 *buf, int len)
{
	static int B_logitech[16] =
	{	0x0, 0x2, 0x4, 0x6, 0x1, 0x3, 0x5, 0x7,
		0x0, 0x1, 0x4, 0x5, 0x2, 0x3, 0x6, 0x7
	};

	mouse_priv *mpriv = MOUSE_PRIV(inp);

	int dx, dy, buttons;
	int hand = mpriv->left_hand ? 8 : 0;

	/* check header */

	if (((buf[0] & 0xe0) != 0x80) || ((buf[1] & 0x80) != 0x00)) {

		DPRINT_EVENTS("Invalid logitech packet\n");
		return 1;
	}

	buttons = B_logitech[hand | (buf[0] & 0x07)];

	dx = (buf[0] & 0x10) ?	(sint8)buf[1] : -(sint8)buf[1];
	dy = (buf[0] & 0x08) ? -(sint8)buf[2] :  (sint8)buf[2];

	mouse_send_movement(inp, dx, dy);
	mouse_send_buttons(inp, buttons, mpriv->button_state);

	mpriv->button_state = buttons;

	DPRINT_EVENTS("Got logitech packet\n");

	return 3;
}


/*
***************************************************************************
 Sun protocol
***************************************************************************
*/

static int parse_sun(gii_input *inp, uint8 *buf, int len)
{
	static int B_sun[16] =
	{	0x0, 0x2, 0x4, 0x6, 0x1, 0x3, 0x5, 0x7,
		0x0, 0x1, 0x4, 0x5, 0x2, 0x3, 0x6, 0x7
	};

	mouse_priv *mpriv = MOUSE_PRIV(inp);

	int dx, dy, buttons;
	int hand = mpriv->left_hand ? 8 : 0;

	/* check header */

	if ((buf[0] & 0xf8) != 0x80) {

		DPRINT_EVENTS("Invalid sun packet\n");
		return 1;
	}

	buttons = B_sun[hand | (~buf[0] & 0x07)];

	dx =  (sint8) buf[1];
	dy = -(sint8) buf[2];

	mouse_send_movement(inp, dx, dy);
	mouse_send_buttons(inp, buttons, mpriv->button_state);

	mpriv->button_state = buttons;

	DPRINT_EVENTS("Got sun packet\n");

	return 3;
}


/*
***************************************************************************
 MouseMan protocol
***************************************************************************
*/

static int parse_mman(gii_input *inp, uint8 *buf, int len)
{
	static int B_mouseman[16] =
	{	0x0, 0x2, 0x1, 0x3, 0x4, 0x6, 0x5, 0x7,
		0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7
	};

	/*  The damned MouseMan has 3/4 byte packets.  The extra byte
	 *  is only there if the middle button is active.
	 *
	 *  This is what we do: when we get the first 3 bytes, we parse
	 *  the info and send off the events, and set a flag to say we
	 *  have seen the first three bytes.
	 * 
	 *  When we get the fourth byte (maybe with the first three,
	 *  or maybe later on), we check if it is a header byte.
	 *  If so, we return 3, otherwise we parse the buttons in it,
	 *  send off the events, and return 4.
	 *
	 *  Note also that unlike the other mices, the mouseman parser
	 *  stores the RAW buttons in priv->button_state.
	 */

	mouse_priv *mpriv = MOUSE_PRIV(inp);

	int dx, dy, buttons;
	int hand = mpriv->left_hand ? 8 : 0;

	/* check header */

	if (((buf[0] & 0x40) != 0x40) || ((buf[1] & 0x40) != 0x00)) {

		DPRINT_EVENTS("Invalid mouseman packet\n");
		return 1;
	}

	/* handle the common 3 bytes */

	if (mpriv->parse_state == 0) {

		buttons = (mpriv->button_state & 0x4) |
			((buf[0] & 0x30) >> 4);

		dx = (sint8) (((buf[0] & 0x03) << 6) | (buf[1] & 0x3f));
		dy = (sint8) (((buf[0] & 0x0c) << 4) | (buf[2] & 0x3f));

		mouse_send_movement(inp, dx, dy);
		mouse_send_buttons(inp, B_mouseman[hand | buttons],
			B_mouseman[hand | mpriv->button_state]);

		mpriv->button_state = buttons;
		mpriv->parse_state  = 1;

		DPRINT_EVENTS("Got mouseman base packet\n");
	}


	/* now look for extension byte */

	if (len < 4) {
		return 0;
	}

	mpriv->parse_state = 0;

	if ((buf[3] & 0xc0) != 0) {
	
		/* 4th byte must be a header byte */
		
		return 3;
	}

	/* handle the extension byte */

	buttons = (mpriv->button_state & 0x3) | ((buf[3] & 0x20) >> 3);

	mouse_send_buttons(inp, B_mouseman[hand | buttons],
		B_mouseman[hand | mpriv->button_state]);

	mpriv->button_state = buttons;

	DPRINT_EVENTS("Got mouseman extension packet\n");

	return 4;
}


/*
***************************************************************************
 PS/2 protocol
***************************************************************************
*/

static int parse_ps2(gii_input *inp, uint8 *buf, int len)
{
	static int B_ps2[16] =
	{	0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7,
		0x0, 0x2, 0x1, 0x3, 0x4, 0x5, 0x6, 0x7
	};

	mouse_priv *mpriv = MOUSE_PRIV(inp);

	int dx, dy, buttons;
	int hand = mpriv->left_hand ? 8 : 0;

	/* Check header byte. */
	if ((buf[0] & 0xc0) != 0) {
		DPRINT_EVENTS("Invalid PS2 packet\n");
		return 1;
	}

	buttons = B_ps2[hand | (buf[0] & 0x07)];

	dx = (buf[0] & 0x10) ? buf[1] - 256 : buf[1];
	dy = (buf[0] & 0x20) ? -(buf[2] - 256) : -buf[2];

	mouse_send_movement(inp, dx, dy);
	mouse_send_buttons(inp, buttons, mpriv->button_state);

	mpriv->button_state = buttons;

	DPRINT_EVENTS("Got PS2 packet\n");

	return 3;
}

parser_type _gii_mouse_parsers[] = {
	{ { "null", NULL }, parse_null, 0 },
	{ { "ms", "Microsoft", NULL }, parse_ms, 3 },
	{ { "msc", "MouseSystems", NULL }, parse_msc, 5 },
	/* Logitech and MMSeries use the same protocol */
	{ { "logi", "Logitech", "mm", "MMSeries", NULL }, parse_logi, 3 },
	/* Sun and busmice use the same protocol */
	{ { "sun", "bm", "BusMouse", NULL }, parse_sun, 3 },
	{ { "mman", "MouseMan", NULL }, parse_mman, 3 },
	/* Serial IntelliMouse or MouseMan+ (unsupported) */
	{ { "ms3", "IntelliMouse", "mman+", NULL }, parse_null },

	{ { "ps2", "PS/2", NULL }, parse_ps2, 3 },
	/* PS/2 MouseMan+ (unsupported) */
	{ { "mman+ps2", "MouseManPlusPS/2", NULL }, parse_null },
	/* PS/2 IntelliMouse (unsupported) */
	{ { "imps2", "IMPS/2", NULL }, parse_null },

	/* Terminator */
	{ { NULL }, NULL, -1 }
};


/*
***************************************************************************
 Common code
***************************************************************************
*/
 
static int do_parse_packet(gii_input *inp)
{
	mouse_priv *mpriv = MOUSE_PRIV(inp);

	int used;

#if 0
	{	int i;

		fprintf(stderr, "Mouse: do_parse_packet [");

		for (i=0; i < (MOUSE_PRIV(inp)->packet_len - 1); i++) {
			fprintf(stderr, "%02x ", 
				MOUSE_PRIV(inp)->packet_buf[i]);
		}

		fprintf(stderr, "%02x]\n", MOUSE_PRIV(inp)->packet_buf[i]);
	}
#endif

	/* call parser function */
	
	used = mpriv->parser(inp, mpriv->packet_buf, 
			     mpriv->packet_len);

	DPRINT_EVENTS("packet used %d bytes\n", used);

	return used;
}

static gii_event_mask GII_mouse_handle_data(gii_input *inp)
{
	mouse_priv *mpriv = MOUSE_PRIV(inp);
	int read_len;
	mpriv->sent = 0;

	/* read the mouse data */
	read_len = MAX_PACKET_BUF - mpriv->packet_len - 1;

	/* ASSERT(read_len >= 1) */
	read_len = read(mpriv->fd, mpriv->packet_buf + mpriv->packet_len, 
			read_len);

	if (read_len == 0) {
		/* End-of-file occured */
		mpriv->eof = 1;
		DPRINT_EVENTS("Mouse: EOF occured on fd: %d\n", mpriv->fd);
		return 0;
	} else if (read_len < 1) {
		/* Error, we try again next time */
		perror("Mouse: Error reading mouse");
		return 0;
	}

	mpriv->packet_len += read_len;
	
	/* parse any packets */
	while (mpriv->packet_len >= mpriv->min_packet_len) {
		int used;

		used = do_parse_packet(inp);

		if (used <= 0) {
			break;	 /* not enough data yet */
		}

		mpriv->packet_len -= used;

		if (mpriv->packet_len > 0) {
			memmove(mpriv->packet_buf, mpriv->packet_buf + used,
				mpriv->packet_len);
		} else {
			mpriv->packet_len = 0;
		}
	}

	DPRINT_EVENTS("Mouse: mouse_handle_data() done.\n");

	return mpriv->sent;
}


gii_event_mask GII_mouse_poll(gii_input *inp)
{
	mouse_priv *mpriv = MOUSE_PRIV(inp);

	if (mpriv->eof) {
		/* End-of-file, don't do any polling */
		return 0;
	}
		
	DPRINT_EVENTS("Mouse: poll(%p)\n", inp);
	
	for (;;) {
		gii_event_mask result = 0;
		fd_set readset;
		struct timeval t = {0,0};
		int rc;

		FD_ZERO(&readset);
		FD_SET(mpriv->fd, &readset);

		rc = select(inp->maxfd, &readset, NULL, NULL, &t);

		if (rc <= 0) return result;

		result |= GII_mouse_handle_data(inp);

		if (mpriv->eof) return result;
	}
}
