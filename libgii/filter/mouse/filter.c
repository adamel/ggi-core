/* $Id$
******************************************************************************

   Filter-mouse - generic mouse event translaator.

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

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <ggi/internal/gii-dl.h>

static void send_devinfo(gii_input *inp);

enum maptype { 
	MAP_KEY,
	MAP_REL,
	MAP_ABS,
	MAP_BUTTON
};

enum axis {
	AX_X,
	AX_Y,
	AX_Z,
	AX_WHEEL
};

struct transform {
	enum axis axis;
	double factor,treshold,higher;
};

typedef struct mapping_entry {

	struct mapping_entry *next;

	enum maptype from;
	uint32	modifier_mask;	/* all modifiers in mask */
	uint32	modifier_value;	/* must match value */
	union	{
		struct key {
			uint32 button, label, symbol;
		} key;
		enum axis axis;
		int button;
	} fromdata;
	enum maptype to;
	union {
		struct transform trans;
		int button;
	} todata;
} mapping_entry;

typedef struct {
	mapping_entry *entry;
	uint32 modifiers;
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


static sint32 getaxis(gii_pmove_event *move,enum axis axis) {
	switch(axis) {
		case AX_X:	return move->x;
		case AX_Y:	return move->y;
		case AX_Z: 	return move->z;
		case AX_WHEEL:	return move->wheel;
	}
	return 0;	/* shouldn't happen. */
}

static void setaxis(gii_pmove_event *move,enum axis axis,sint32 value) {
	switch(axis) {
		case AX_X:	move->x=value;
		case AX_Y:	move->y=value;
		case AX_Z: 	move->z=value;
		case AX_WHEEL:	move->wheel=value;
	}
}

static sint32 gettrans(struct transform *tf,double invalue) {
	return invalue*tf->factor+
		(fabs(invalue)>tf->treshold) ? invalue*tf->higher : 0 ;
}

#define HASREL 1
#define HASABS 2

static int
GII_fmouse_handler(gii_input *inp, gii_event *event)
{
	fmouse_priv   *priv = inp->priv;
	mapping_entry *entry;
	int ret = 0;
	int has = 0;
	int invalue=0;
	static int di_sent=0;
	gii_pmove_event pmrel,pmabs;
	
	if (di_sent==0) { di_sent=1;send_devinfo(inp); }
	
	GIIDPRINT_MISC("filter-mouse: Filt check.\n");
	if (event->any.origin==inp->origin) 
		return 0;	/* avoid recursion ! */
	GIIDPRINT_MISC("filter-mouse: Real check.\n");

	if (event->any.type==evKeyPress  ||
	    event->any.type==evKeyRepeat ||
	    event->any.type==evKeyRelease) {
		priv->modifiers=event->key.modifiers;
	}

	for(entry = priv->entry;entry;entry = entry->next) {


		GIIDPRINT_MISC("filter-mouse: Checking entry %p.\n",entry);
		if ((priv->modifiers&entry->modifier_mask)!=
		    entry->modifier_value) continue;	/* Modifiers are wrong. Forget it. */

		switch(entry->from) {
			case MAP_KEY: 
				if (event->any.type==evKeyPress||
				    event->any.type==evKeyRepeat) invalue=1;
				else if (event->any.type==evKeyRelease) invalue=0;
				else continue;
				if (entry->fromdata.key.button!=GIIK_NIL&&
				    entry->fromdata.key.button!=event->key.button) continue;
				if (entry->fromdata.key.label!=GIIK_NIL&&
				    entry->fromdata.key.label!=event->key.label) continue;
				if (entry->fromdata.key.symbol!=GIIK_NIL&&
				    entry->fromdata.key.symbol!=event->key.sym) continue;
				break;
			case MAP_REL:
				if (event->any.type==evPtrRelative) 
					invalue=getaxis(&event->pmove,entry->fromdata.axis);
				else continue;
				break;
			case MAP_ABS:
				if (event->any.type==evPtrAbsolute) 
					invalue=getaxis(&event->pmove,entry->fromdata.axis);
				else continue;
				break;
			case MAP_BUTTON:
				if (event->any.type==evPtrButtonPress &&
				    event->pbutton.button==entry->fromdata.button) invalue=1;
				else if (event->any.type==evPtrButtonRelease &&
				    event->pbutton.button==entry->fromdata.button) invalue=0;
				else continue;
				break;
		}
		switch(entry->to) {
			case MAP_REL:
				setaxis(&pmrel,entry->todata.trans.axis,gettrans(&entry->todata.trans,invalue));
				ret=1;has|=HASREL;
				break;
			case MAP_ABS:
				setaxis(&pmabs,entry->todata.trans.axis,gettrans(&entry->todata.trans,invalue));
				ret=1;has|=HASABS;
				break;
			case MAP_BUTTON:
				fmouse_send_pbutton(inp, 
					invalue ? evPtrButtonPress :
						evPtrButtonRelease, 
					entry->todata.button);
				ret=1;
				break;
			default:continue; /* Something is WRONG here. */
		}
	}
	GIIDPRINT_MISC("filter-mouse: Checking entry %p.\n",entry);

	if (has&HASABS) {
		_giiEvQueueAdd(inp, (gii_event *) &pmabs);
	}
	if (has&HASREL) {
		_giiEvQueueAdd(inp, (gii_event *) &pmrel);
	}
	
	if (ret) GIIDPRINT_MISC("filter-mouse: Eating event.\n");

	return ret;
}

static int GII_fmouse_close(gii_input *inp)
{
	fmouse_priv   *priv = inp->priv;
	mapping_entry *entry,*next;

	GIIDPRINT_MISC("GII_fmouse_close(%p) called\n", inp);

	entry=priv->entry;
	while(entry) {
		next=entry->next;
		free(entry);
		entry=next;
	}

	free(priv);

	return 0;
}

static gii_cmddata_getdevinfo devinfo =
{
	"Mouse filter",	/* long device name */
	"mouf",		/* shorthand */
	emPointer,	/* can_generate */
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

static int fmouse_doload(const char *filename,fmouse_priv *priv) {

	FILE *infile;
	char buffer[2048];

	GIIDPRINT_MISC("filter-keymap opening config \"%s\" called\n", 
		       filename ? filename : "(nil)");
	if ( NULL==(infile=fopen(filename,"r")) ) {
		return GGI_ENOFILE;
	}
	while(fgets(buffer,2048,infile)) {
		GIIDPRINT_MISC("filter-mouse should parse %s\n",buffer);
	}
	fclose(infile);
	return 0;
}

static int fmouse_loadmap(const char *args,fmouse_priv *priv) {

	const char *dirname;
	char fname[2048];
	char appendstr[] = "/filter/mouse";

	if (args&&*args) return fmouse_doload(args,priv);

	dirname = ggGetUserDir();
	if (strlen(dirname) + sizeof(appendstr) < 2048) {
		sprintf(fname, "%s%s", dirname, appendstr);
		if (fmouse_doload(fname,priv)
		    == 0) {
			return 0;
		}
	}

	dirname = giiGetConfDir();
	if (strlen(dirname) + sizeof(appendstr) < 2048) {
		sprintf(fname, "%s%s", dirname, appendstr);
		if (fmouse_doload(fname,priv)
		    == 0) {
			return 0;
		}
	}
	return 1;	/* Failure */
}

#ifdef THIS_FILTER_ACTUALLY_WORKS
static mapping_entry test={ 
	NULL,
	MAP_KEY,
	0,0,
	{
		{0xffff,0xffff,0xffff}
	},
	MAP_BUTTON,
	{
		5
	}
};
#endif

int GIIdlinit(gii_input *inp, const char *args, void *argptr)
{
	fmouse_priv   *priv;

	GIIDPRINT_MISC("filter-mouse init(%p, \"%s\") called\n", inp,
		       args ? args : "");

	fprintf(stderr, "This filter is non-functional...\n");
	return GGI_EUNKNOWN;

	priv = malloc(sizeof(fmouse_priv));
        if (priv == NULL) return GGI_ENOMEM;

	priv->entry = NULL;
	priv->modifiers = 0;
        fmouse_loadmap(args,priv);
	
	inp->priv       = priv;
	inp->GIIhandler = GII_fmouse_handler;
	inp->GIIclose   = GII_fmouse_close;
	inp->devinfo    = &xdevinfo;
	xdevinfo.origin = inp->origin;

	GIIDPRINT_MISC("filter-mouse fully up\n");

	return 0;
}
