/* $Id$
******************************************************************************

   Filter-mouse - generic mouse event generator.

   Copyright (C) 1998 Andreas Beck      [becka@ggi-project.org]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <stdlib.h>
#include <string.h>

#include <ggi/internal/gii-dl.h>

enum maptype { 
	MAP_NONE, 
	MAP_KEY_TO_BUTTON,
	MAP_KEY_TO_REL,
	MAP_KEY_TO_ABS,
};

typedef struct mapping_entry {

	struct mapping_entry *next;

	enum maptype type;
	uint32	number;		/* key/axis */
	uint32	modifier_mask;	/* all modifiers in mask */
	uint32	modifier_value;	/* must match value */
	uint32	to;		/* key/axis */
	sint32	speed;		/* ticks to go */
} mapping_entry;

static mapping_entry test[]= {
	{
		NULL,
		MAP_KEY_TO_BUTTON,
		
		GIIK_Enter,
		(1<<GII_KM_ALT),
		(1<<GII_KM_ALT),

		GII_PBUTTON_LEFT,
		0
	},
	{
		NULL,
		MAP_KEY_TO_REL,

		GIIK_Left,
		(1<<GII_KM_ALT),
		(1<<GII_KM_ALT),

		0,
		-1
	},
	{
		NULL,
		MAP_KEY_TO_REL,

		GIIK_Right,
		(1<<GII_KM_ALT),
		(1<<GII_KM_ALT),

		0,
		1
	},
	{
		NULL,
		MAP_KEY_TO_REL,

		GIIK_Up,
		(1<<GII_KM_ALT),
		(1<<GII_KM_ALT),

		1,
		-1
	},
	{
		NULL,
		MAP_KEY_TO_REL,

		GIIK_Down,
		(1<<GII_KM_ALT),
		(1<<GII_KM_ALT),

		1,
		1
	}
};

typedef struct {
	mapping_entry *entry;
} fmouse_priv;

static void
fmouse_send_pbutton(gii_input *inp, uint8 type, uint32 nr)
{
	gii_event ev;

	_giiEventBlank(&ev, sizeof(gii_pbutton_event));
	ev.pbutton.type = type;
	ev.pbutton.size = sizeof(gii_pbutton_event);
	ev.pbutton.origin = inp->origin;
	ev.pbutton.target = GII_EV_TARGET_ALL;
	ev.pbutton.button = nr;
	_giiEvQueueAdd(inp, &ev);
}

static void
fmouse_send_pmove(gii_input *inp, uint8 type, uint32 nr, sint32 speed)
{
	gii_event ev;

	_giiEventBlank(&ev, sizeof(gii_pmove_event));
	ev.pmove.type = type;
	ev.pmove.size = sizeof(gii_pmove_event);
	ev.pmove.origin = inp->origin;
	ev.pmove.target = GII_EV_TARGET_ALL;
	ev.pmove.x = ev.pmove.y = ev.pmove.z = ev.pmove.wheel =0;
	switch(nr)
	{ case 0:
	  default:
		ev.pmove.x = speed;break;
	  case 1:
		ev.pmove.y = speed;break;
	  case 2:
		ev.pmove.z = speed;break;
	  case 3:
		ev.pmove.wheel = speed;break;
	}

	_giiEvQueueAdd(inp, &ev);
}

static int
GII_fmouse_handler(gii_filter *filt, gii_input *inp, gii_event *event)
{
	fmouse_priv   *priv = filt->priv;
	mapping_entry *entry;
	int ret = 0;
	
	entry = priv->entry;
	while (entry) {
		switch (entry->type) {
		case MAP_KEY_TO_BUTTON:
			if ((event->any.type==evKeyPress ||
			     event->any.type==evKeyRelease) &&
			    event->key.sym==entry->number &&
			    (event->key.modifiers & entry->modifier_mask)
			    == entry->modifier_value) {
				fmouse_send_pbutton(inp, event->any.type
						    == evKeyRelease
						    ? evPtrButtonRelease
						    : evPtrButtonPress,
						    entry->to);
				GIIDPRINT_MISC("Have Key-to-button.\n");
			}
			break;
		case MAP_KEY_TO_REL:
			if ((event->any.type==evKeyPress ||
			       event->any.type==evKeyRepeat) &&
			    event->key.sym==entry->number &&
			    (event->key.modifiers & entry->modifier_mask)
			    == entry->modifier_value) {
				fmouse_send_pmove(inp, evPtrRelative,
						  entry->to, entry->speed);
				GIIDPRINT_MISC("Have Key-to-Rel Press.\n");
			}
			break;
		case MAP_KEY_TO_ABS:
			if ((event->any.type==evKeyPress ||
			     event->any.type==evKeyRepeat) &&
			    event->key.sym==entry->number &&
			    (event->key.modifiers & entry->modifier_mask) 
			    == entry->modifier_value ) {
				fmouse_send_pmove(inp, evPtrAbsolute,
						  entry->to, entry->speed);
				GIIDPRINT_MISC("Have Key-to-Abs Press.\n");
			}
			break;
		default:
			GIIDPRINT_MISC("filter-mouse: illegal mapping.\n");
			break;
		}
		entry = entry->next;
	}
	
	return ret;
}

static int GII_fmouse_close(gii_filter *filt)
{
	GIIDPRINT_MISC("GII_fmouse_close(%p) called\n", filt);

	free(filt->priv);

	return 0;
}

int GIIdlinit(gii_filter *filt, const char *args, void *argptr)
{
	fmouse_priv   *priv;

	GIIDPRINT_MISC("filter-mouse init(%p, \"%s\") called\n", filt,
		       args ? args : "");

	priv = malloc(sizeof(fmouse_priv));
        if (priv == NULL) return GGI_ENOMEM;

	test[0].next = &test[1];
	test[1].next = &test[2];
	test[2].next = &test[3];
	test[3].next = &test[4];
	priv->entry = &test[0];	/* TEST */
	
	filt->priv    = priv;
	filt->handler = GII_fmouse_handler;
	filt->close   = GII_fmouse_close;

	GIIDPRINT_MISC("filter-mouse fully up\n");

	return 0;
}
