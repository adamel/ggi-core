/* $Id$
***************************************************************************

   Graphics library for GGI.  Events for AA target.

   Copyright (C) 1998 Steve Cheng     [steve@ggi-project.org]
   Copyright (C) 1997 Andreas Beck    [becka@ggi-project.org]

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

#include <stdlib.h>
#include <string.h>

#include "aavisual.h"

#define LATIN_KEY(x)    (x)

static void add_key_event(gii_input_t inp, int key, ggi_event_mask type)
{
	ggi_event ggievent;

	_giiEventBlank(&ggievent);

	if(type==evKeyRelease)
		key &= ~AA_RELEASE;
	
	switch(key)
	{
		case AA_UP: 		key = GIIK_Up;
		case AA_DOWN:		key = GIIK_Down;
		case AA_LEFT:		key = GIIK_Left;
		case AA_RIGHT:		key = GIIK_Right;
		case AA_BACKSPACE:	key = LATIN_KEY(8);
		case AA_ESC:		key = LATIN_KEY(27);
		/*default:		key = LATIN_KEY(key);*/
	}

	ggievent.any.size = sizeof(ggi_key_event);
	ggievent.any.type = type;

	ggievent.key.sym = 
	ggievent.key.label = 
	ggievent.key.button = key;
	
	_giiEvQueueAdd(inp, &ggievent);
}



/************************** GGI Functions ***************************/
/* Event Handling */
ggi_event_mask GII_aa_poll(gii_input_t inp)
{

	struct AAhooks *aahook=inp->priv;
	ggi_event_mask evmask = 0;
	int lastkey = 0, lastbutton = 0;
	int n;

	DPRINT_EVENTS("GII_aa_poll\n");

	if(!aahook->context) 
		return 0;

	do {
		n = aa_getevent(aahook->context, 0);

		DPRINT_EVENTS("AA: got event %x\n",n);


		if(n==AA_MOUSE)
		{
			ggi_event ggievent;
			int x, y, b;

			aa_getmouse(aahook->context, &x, &y, &b);

			evmask |= emPtrAbsolute;

			_giiEventBlank(&ggievent);
			ggievent.any.size = sizeof(ggi_pmove_event);
			ggievent.any.type = evPtrAbsolute;

			/* Mouse movement is in screen coordinates;
			   we assume one screen pixel : four image pixels */
			ggievent.pmove.x = x*2;
			ggievent.pmove.y = y*2;

			_giiEvQueueAdd(inp, &ggievent);

#if 0
			/* Now check the buttons */
			if (b!=lb)
			{
				_giiEventBlank(&ggievent);
				ggievent.any.size = sizeof(ggi_pbutton_event);

				if ( (b^lb) & b )
					ggievent.any.type = evPtrButtonPress;
				else 
					ggievent.any.type = evPtrButtonRelease;

				ggievent.pbutton.state=b;
				ggievent.pbutton.button=b^lb;

				aahook->lb = lb = b;
					
				_ggiEvQueueAdd(inp, &ggievent);
			}
#endif
		}
		
		/* No more events.  If lastkey != 0, we release that key. */
		else if(n==AA_NONE && lastkey)
		{
			evmask |= emKeyRelease;
			add_key_event(inp, lastkey, evKeyRelease);
			lastkey = 0;
		}
		
		else if(n==AA_RESIZE || n==AA_UNKNOWN) {
		}

		else if (n>=1 && n<=AA_RELEASE)
		{
			/* First hit */
			if(lastkey == 0) {
				evmask |= emKeyPress;
				add_key_event(inp, n, evKeyPress);
			}

			/* Repeated keypress */
			else if(lastkey == n) {
				evmask |= emKeyRepeat;
				add_key_event(inp, n, evKeyRepeat);
			}

			/* whoops!  different key!  We send a release for
			   the lastkey first. */
			else {
				evmask |= emKeyRelease | emKeyPress;
				add_key_event(inp, lastkey, evKeyRelease);
				add_key_event(inp, n, evKeyPress);
			}

			lastkey = n;
		} 

		else if (n>AA_RELEASE)
		{
			/* Release given key.  It should match lastkey,
			   but if it doesn't, tough luck, we clear it anyway. */

			evmask |= emKeyRelease;
			add_key_event(inp, n, evKeyRelease);
			lastkey = 0;
		} 

	} while (n!=AA_NONE);

	return evmask;
}
