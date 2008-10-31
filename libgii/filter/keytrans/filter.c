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

#include "config.h"
#include <ggi/gg.h>
#include <ggi/internal/gg_replace.h>	/* for snprintf() */
#include <ggi/gii.h>
#include <ggi/gii-module.h>
#include <ggi/gii-keyboard.h>
#include <ggi/internal/gii_debug.h>

typedef struct mapentry {
	/* GIIK_NIL means dontcare/dontchange. */
	uint32_t modifier_mask;	/* all modifiers in mask */
	uint32_t modifier_value;	/* must match value */
	uint32_t symin, labelin, buttonin;	/* incoming keyvalues */
	uint32_t modifier_changemask;	/* change these bits from the original */
	uint32_t modifier_ormask;	/* set these bits */
	uint32_t symout, labelout, buttonout;	/* outgoing keyvalues */
} mapping_entry;

struct fkey_priv {
	mapping_entry *table;
	int numentries;
};

static void
fkey_send_key(struct gii_source *src, uint8_t type, uint32_t modifier,
	      uint32_t button, uint32_t label, uint32_t symbol)
{
	gii_event ev;

	giiEventBlank(&ev, sizeof(gii_key_event));
	ev.pbutton.type = type;
	ev.key.size = sizeof(gii_key_event);
	ev.key.origin = src->origin;
	ev.key.target = GII_EV_TARGET_ALL;
	ev.key.button = button;
	ev.key.label = label;
	ev.key.sym = symbol;
	giiPostEvent(src, &ev);
}

static int GII_fkey_handler(struct gii_source *src, gii_event * event)
{
	struct fkey_priv *priv = src->priv;
	mapping_entry *entry;
	int x;

	DPRINT_MISC("filter-keymap: Filt check.\n");
	if (event->any.origin == src->origin)
		return 0;	/* avoid recursion ! */
	DPRINT_MISC("filter-keymap: Real check.\n");

	if (event->any.type != evKeyPress &&
	    event->any.type != evKeyRelease &&
	    event->any.type != evKeyRepeat)
		return 0;	/* No keyboard event - ignore it */

	DPRINT_MISC("filter-keymap: Key event - looking.\n");

	for (x = priv->numentries, entry = priv->table; x--; entry++) {
		DPRINT_MISC("filter-keymap: Table.\n");
		if ((event->key.modifiers & entry->modifier_mask) ==
		    entry->modifier_value && (entry->symin == GIIK_NIL
					      || entry->symin ==
					      event->key.sym)
		    && (entry->labelin == GIIK_NIL
			|| entry->labelin == event->key.label)
		    && (entry->buttonin == GIIK_NIL
			|| entry->buttonin == event->key.button))
		{
			DPRINT_MISC
			    ("filter-keymap: Key event - got it - sending.\n");
			fkey_send_key(src, event->key.type,
				      (event->key.modifiers & ~entry->modifier_changemask) | entry->modifier_ormask,
				      (entry->buttonout ==
				       GIIK_NIL) ? event->key.button : entry->buttonout,
				      (entry->labelout ==
				       GIIK_NIL) ? event->key.label : entry->labelout,
				      (entry->symout == GIIK_NIL) ? event->key.sym : entry->symout);
			return 1;
		}
	}
	return 0;
}

static void GII_fkey_close(struct gii_source *src)
{
	struct fkey_priv *priv = src->priv;
	DPRINT_MISC("GII_fkey_close(%p) called\n", src);

	free(priv->table);
	free(src->priv);
}

static struct gii_cmddata_devinfo devinfo = {
	"Keymap filter",	/* device name */
	GII_VENDOR_GGI_PROJECT,
	GII_PRODUCT_GGI_PROJECT,
	emKey | emValuator,
	1,
	0,			/* num_axes */
	4,			/* num_buttons */
};

static int fkey_doload(const char *filename, struct fkey_priv *priv)
{

	FILE *infile;
	mapping_entry *newmap, mapbuf;
	char buffer[2048];

	DPRINT_MISC("filter-keymap opening config \"%s\" called\n",
		    filename ? filename : "(nil)");

	infile = fopen(filename, "r");
	if (infile == NULL) {
		return GGI_ENOFILE;
	}
	while (fgets(buffer, sizeof(buffer), infile)) {
		if (10 != sscanf(buffer, "%"SCNu32" %"SCNu32" %"SCNu32
				 " %"SCNu32" %"SCNu32" %"SCNu32" %"SCNu32
				 " %"SCNu32" %"SCNu32" %"SCNu32,
				 &mapbuf.modifier_mask,
				 &mapbuf.modifier_value,
				 &mapbuf.buttonin,
				 &mapbuf.labelin,
				 &mapbuf.symin,
				 &mapbuf.modifier_changemask,
				 &mapbuf.modifier_ormask,
				 &mapbuf.buttonout,
				 &mapbuf.labelout, &mapbuf.symout))
			continue;	/* Seems not a legal entry */
		DPRINT_MISC("filter-keymap have entry #%d\n",
			    priv->numentries);
		newmap =
		    realloc(priv->table,
			    (priv->numentries +
			     1) * sizeof(mapping_entry));
		if (newmap) {
			priv->table = newmap;
			priv->table[priv->numentries] = mapbuf;
			priv->numentries++;
		} else {
			free(priv->table);
			fclose(infile);
			return GGI_ENOMEM;
		}
	}
	fclose(infile);
	return 0;
}

static int fkey_loadmap(const char *args, struct fkey_priv *priv)
{

	const char *dirname;
	char fname[2048];
	char appendstr[] = "/filter/keytrans";

	if (args && *args)
		return fkey_doload(args, priv);

	dirname = ggGetUserDir();
	if (strlen(dirname) + sizeof(appendstr) < sizeof(fname)) {

		snprintf(fname, sizeof(fname), "%s%s", dirname, appendstr);
		if (fkey_doload(fname, priv) == 0) {
			return 0;
		}
	}

	dirname = ggGetEnv(libgii, "CONFDIR");
	if (strlen(dirname) + sizeof(appendstr) < sizeof(fname)) {

		snprintf(fname, sizeof(fname), "%s%s", dirname, appendstr);
		if (fkey_doload(fname, priv) == 0) {
			return 0;
		}
	}
	return 1;		/* Failure */
}


static int
GII_filter_keytrans_init(struct gii_source *src,
			 const char *target,
			 const char *args, void *argptr)
{
	struct fkey_priv *priv;

	DPRINT_LIBS("GIIdl_filter_keytrans(%p, \"%s\", \"%s\", %p) called\n",
		src, target, args ? args : "", argptr);

	priv = calloc(1, sizeof(struct fkey_priv));
	if (priv == NULL)
		return GGI_ENOMEM;

	if (giiAddDevice(src, &devinfo, NULL) == 0) {
		free(priv);
		return GGI_ENOMEM;
	}


	priv->table = NULL;
	priv->numentries = 0;
	fkey_loadmap(args, priv);

	src->priv = priv;
	src->ops.filter = GII_fkey_handler;
	src->ops.close = GII_fkey_close;

	DPRINT_MISC("filter-keymap fully up\n");

	return 0;
}


struct gii_module_source GII_filter_keytrans = {
	GG_MODULE_INIT("filter-keytrans", 0, 1, GII_MODULE_SOURCE),
	GII_filter_keytrans_init
};

static struct gii_module_source *_GIIdl_filter_keytrans[] = {
	&GII_filter_keytrans,
	NULL
};

EXPORTFUNC int GIIdl_filter_keytrans(int item, void **itemptr);
int GIIdl_filter_keytrans(int item, void **itemptr)
{
	struct gii_module_source ***modulesptr;
	switch (item) {
	case GG_DLENTRY_MODULES:
		modulesptr = (struct gii_module_source ***) itemptr;
		*modulesptr = _GIIdl_filter_keytrans;
		return GGI_OK;
	default:
		*itemptr = NULL;
	}
	return GGI_ENOTFOUND;
}
