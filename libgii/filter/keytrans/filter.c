/* $Id$
******************************************************************************

   Filter-keytrans - generic key event translator.

   Copyright (C) 1999 Andreas Beck      [becka@ggi-project.org]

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

static void send_devinfo(gii_input *inp);

typedef struct mapentry {
  /* GIIK_NIL means dontcare/dontchange. */
	uint32	modifier_mask;	/* all modifiers in mask */
	uint32	modifier_value;	/* must match value */
	uint32  symin,labelin,buttonin;	/* incoming keyvalues */
	uint32  modifier_changemask;	/* change these bits from the original */
	uint32  modifier_ormask;	/* set these bits */
	uint32  symout,labelout,buttonout;	/* outgoing keyvalues */
} mapping_entry;

mapping_entry test[]={
	{0,0,GIIK_NIL,GIIK_NIL,
	 0,0,'A','A',GIIK_NIL}
};

typedef struct {
	mapping_entry *table;
	int numentries;
} fkey_priv;
 
static void
fkey_send_key(gii_input *inp, uint8 type, uint32 modifier, 
	uint32 button, uint32 label, uint32 symbol)
{
	gii_event ev;

	_giiEventBlank(&ev, sizeof(gii_key_event));
	ev.pbutton.type = type;
	ev.key.size     = sizeof(gii_key_event);
	ev.key.origin   = inp->origin;
	ev.key.target   = GII_EV_TARGET_ALL;
	ev.key.button   = button;
	ev.key.label    = label;
	ev.key.sym      = symbol;
	_giiEvQueueAdd(inp, &ev);
}

static int
GII_fkey_handler(gii_input *inp, gii_event *event)
{
	fkey_priv   *priv = inp->priv;
	mapping_entry *entry;
	int x;
	static int di_sent=0;
	
	if (di_sent==0) { di_sent=1;send_devinfo(inp); }
	
	GIIDPRINT_MISC("filter-keymap: Filt check.\n");
	if (event->any.origin==inp->origin) 
		return 0;	/* avoid recursion ! */
	GIIDPRINT_MISC("filter-keymap: Real check.\n");

	if (event->any.type!=evKeyPress &&
		event->any.type!=evKeyRelease &&
		event->any.type!=evKeyRepeat)
		return 0; /* No keyboard event - ignore it */

	for(x=priv->numentries,entry=priv->table;x--;entry++) {
		GIIDPRINT_MISC("filter-keymap: Table.\n");
		if ( (event->key.modifiers&entry->modifier_mask) == entry->modifier_value &&
		     (entry->symin   ==GIIK_NIL || entry->symin   ==event->key.sym) && 
		     (entry->labelin ==GIIK_NIL || entry->labelin ==event->key.label) && 
		     (entry->buttonin==GIIK_NIL || entry->buttonin==event->key.button) ) {
			fkey_send_key(inp,
				event->key.type,
				(event->key.modifiers&~entry->modifier_changemask)|entry->modifier_ormask,
				(entry->buttonin==GIIK_NIL) ? event->key.button : entry->buttonin,
				(entry->labelin ==GIIK_NIL) ? event->key.label  : entry->labelin,
				(entry->symin   ==GIIK_NIL) ? event->key.sym    : entry->symin
				);
			return 1;
		}
	}
	return 0;
}

static int GII_fkey_close(gii_input *inp)
{
	GIIDPRINT_MISC("GII_fkey_close(%p) called\n", inp);

	free(inp->priv);

	return 0;
}

static gii_cmddata_getdevinfo devinfo =
{
	"Keymap filter",	/* long device name */
	"keyf",		/* shorthand */
	emKey,	/* can_generate */
	4,		/* num_buttons	(no supported device have more) */
	0		/* num_axes 	(only for valuators) */
};

static gii_deviceinfo xdevinfo =
{
	NULL,
	0,
	&devinfo,
	NULL
};

static void send_devinfo(gii_input *inp)
{
	gii_event ev;
	gii_cmddata_getdevinfo *dinfo;
	int size = sizeof(gii_cmd_nodata_event)+sizeof(gii_cmddata_getdevinfo);

	_giiEventBlank(&ev, size);
	
	ev.any.size   = size;
	ev.any.type   = evCommand;
	ev.any.origin = inp->origin;
	ev.cmd.code   = GII_CMDCODE_GETDEVINFO;

	dinfo = (gii_cmddata_getdevinfo *) &ev.cmd.data;
	*dinfo = devinfo;

	_giiEvQueueAdd(inp, &ev);
}

static int fkey_loadmap(const char *args) {
	if (!args) args="defaultpath";
	return 1;	/* FIXME ! */
}

int GIIdlinit(gii_input *inp, const char *args, void *argptr)
{
	fkey_priv   *priv;

	GIIDPRINT_MISC("filter-keymap init(%p, \"%s\") called\n", inp,
		       args ? args : "");

	priv = malloc(sizeof(fkey_priv));
        if (priv == NULL) return GGI_ENOMEM;

	priv->table = &test[0];	/* TEST */
	priv->numentries = 1;
	fkey_loadmap(args);
	
	inp->priv       = priv;
	inp->GIIhandler = GII_fkey_handler;
	inp->GIIclose   = GII_fkey_close;
	inp->devinfo    = &xdevinfo;
	xdevinfo.origin = inp->origin;

	GIIDPRINT_MISC("filter-keymap fully up\n");

	return 0;
}
