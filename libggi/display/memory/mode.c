/* 
   Display memory : mode management

   Copyright (C) 1997 Jason McMullan  [jmcc@ggi-project.org]
   Copyright (C) 1998 Steve Cheng    [steve@ggi-project.org]
   Copyright (C) 1998 Andrew Apted  [andrew@ggi-project.org]

   If you do any modifications, I would like you to send diffs to me
   to allow for collecting a more and more complete set of drivers and
   to improve existing ones.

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

   ----------------------------------------------------------------------

   $Id$
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ggi-dl.h"

static void _GGIfreedbs(ggi_visual *vis) 
{
	int i;

	for (i=LIBGGI_APPLIST(vis)->num-1; i >= 0; i--) {
		free(LIBGGI_APPBUFS(vis)[i]->write);
		_ggi_db_del_buffer(LIBGGI_APPLIST(vis), i);
	}
}

static void setup_pixfmt(ggi_pixelformat *pixfmt, ggi_graphtype gt)
{
	pixfmt->depth = GT_DEPTH(gt);
        pixfmt->size  = GT_SIZE(gt);

	switch (GT_SCHEME(gt)) {

	case GT_PALETTE:
	case GT_GREYSCALE:

		pixfmt->clut_mask = (1 << pixfmt->depth) - 1;
		return;

	case GT_TEXT:

		switch (GT_SIZE(gt)) {

		case 16:
			pixfmt->texture_mask = 0x00FF;
			pixfmt->fg_mask      = 0x0F00;
			pixfmt->bg_mask      = 0xF000;
			return;

		case 32:
			pixfmt->texture_mask = 0xFF000000;
			pixfmt->fg_mask      = 0x000000FF;
			pixfmt->bg_mask      = 0x0000FF00;
			return;
		}
		break;
		
	case GT_TRUECOLOR:

		if (pixfmt->depth >= 3) {

			int rnum = (pixfmt->depth+1) / 3;
			int gnum = (pixfmt->depth+2) / 3;
			int bnum = (pixfmt->depth)   / 3;

			pixfmt->red_mask   = ((1 << rnum)-1) << (bnum+gnum);
			pixfmt->green_mask = ((1 << gnum)-1) << (bnum);
			pixfmt->blue_mask  = ((1 << bnum)-1);
		}
	}

	fprintf(stderr, "SETUP_PIXFMT: unsupported graphtype!"
		" (0x%08x)\n", gt);

	pixfmt->depth = pixfmt->size = 0;
}

/*
 * _Attempt_ to get the default framebuffer.. 
 */
static int _GGIgetmmap(ggi_visual *vis,ggi_mode *mode)
{
	char *fbaddr;

	_GGIfreedbs(vis);

	fbaddr = _ggi_malloc(LIBGGI_FB_SIZE(mode));

	setup_pixfmt(LIBGGI_PIXFMT(vis), mode->graphtype);

	/* Set up directbuffer */
	_ggi_db_add_buffer(LIBGGI_APPLIST(vis), _ggi_db_get_new());
	LIBGGI_APPBUFS(vis)[0]->frame = 0;
	LIBGGI_APPBUFS(vis)[0]->type = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_APPBUFS(vis)[0]->read = LIBGGI_APPBUFS(vis)[0]->write = fbaddr;
	LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride
		= ((GT_SIZE(mode->graphtype) * mode->virt.x)+7) / 8;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

	/* Set up palette */

	if (GT_SCHEME(LIBGGI_GT(vis)) == GT_PALETTE) {
		vis->palette = _ggi_malloc((1 << GT_DEPTH(LIBGGI_GT(vis)))*
					sizeof(ggi_color));
	}
	
	return 0;
}

int GGIgetapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
{
	ggi_mode *mode = LIBGGI_MODE(vis);

	strcpy(arguments,"");

	switch(num) { 

	case 0: strcpy(apiname, "display-memory");
		return 0;

	case 1: strcpy(apiname, "generic-stubs");
		return 0;
		
	case 2: if (GT_SCHEME(LIBGGI_GT(vis)) == GT_TEXT) {
			sprintf(apiname, "generic-text-%d",
				GT_SIZE(mode->graphtype));
			return 0;
		}

		sprintf(apiname, "generic-linear-%d%s", 
			GT_SIZE(LIBGGI_GT(vis)),
			(LIBGGI_GT(vis) & GT_SUB_HIGHBIT_RIGHT) ? "-r" : "");
		return 0;

	case 3: if (GT_SCHEME(LIBGGI_MODE(vis)->graphtype) == GT_TEXT)
			return -1;

		strcpy(apiname, "generic-color");
		return 0;
	}

	return -1;
}

static int _GGIdomode(ggi_visual *vis,ggi_mode *mode)
{
	int err;
	ggi_suggest sug;

	DPRINT("display-memory: _GGIdomode: called\n");

	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);

	DPRINT("display-memory: _GGIdomode: zap\n");

	if ((err=_GGIgetmmap(vis,mode)) != 0)
		return err;

	DPRINT("display-memory: _GGIdomode: got mmap\n");

	for(sug.id=1;0==GGIgetapi(vis,sug.id,sug.name,sug.args);sug.id++) {

		err=(_ggiOpenDL(vis,sug.name,sug.args)==NULL);

		if (err) {
			fprintf(stderr,"display-memory: Can't open the "
				"%s (%s) library.\n", sug.name, sug.args);
			return err;
		} else {
			DPRINT("Success in loading %s (%s)\n",
				sug.name, sug.args);
		}
	}

	return 0;
}

int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{ 
	int err;

	DPRINT("display-memory: GGIsetmode: called\n");

	if (vis==NULL) {
		DPRINT("Visual==NULL\n");
		return -1;
	}
	
	if ((err=ggiCheckMode(vis, mode)) != 0)
		return err;

	/* some elements of the mode setup rely on this. */
	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));

	err=_GGIdomode(vis, mode);
	DPRINT("display-memory: GGIsetmode: domode=%d\n",err);
	if (err)
		return err;

	ggiIndicateChange(vis, GGI_CHG_APILIST);
	DPRINT("display-memory:GGIsetmode: change indicated\n",err);

	return 0;
}

int GGIcheckmode(ggi_visual *vis, ggi_mode *mode)
{
	int err=0;

	if (vis==NULL || mode==NULL || LIBGGI_MODE(vis)==NULL)
		return -1;

	/* handle AUTO */

	if (mode->visible.x==GGI_AUTO && mode->virt.x==GGI_AUTO) {
		mode->visible.x = mode->virt.x = 640;
	} else if (mode->visible.x == GGI_AUTO) {
		mode->visible.x = mode->virt.x;
	} else if (mode->virt.x == GGI_AUTO) {
		mode->virt.x = mode->visible.x;
	}

	if (mode->visible.y==GGI_AUTO && mode->virt.y==GGI_AUTO) {
		mode->visible.y = mode->virt.y = 400;
	} else if (mode->visible.y == GGI_AUTO) {
		mode->visible.y = mode->virt.y;
	} else if (mode->virt.y == GGI_AUTO) {
		mode->virt.y = mode->visible.y;
	}

	if (GT_SCHEME(mode->graphtype) == GT_AUTO) {
		mode->graphtype |= (GT_DEPTH(mode->graphtype) <= 8) ?
			GT_PALETTE : GT_TRUECOLOR;
	}
		
	/* !!! FIXME: the following isn't quite right */
	if (GT_SIZE(mode->graphtype)==GT_AUTO &&
	    GT_DEPTH(mode->graphtype)==GT_AUTO) {
		mode->graphtype |= 8 | (8 << GT_SIZE_SHIFT);
	} else if (GT_DEPTH(mode->graphtype)==GT_AUTO) {
		mode->graphtype |= GT_SIZE(mode->graphtype);
	} else if (GT_SIZE(mode->graphtype)==GT_AUTO) {
		mode->graphtype |= ((GT_DEPTH(mode->graphtype)+7)/8) <<
			GT_SIZE_SHIFT;
	}

	if (mode->frames == GGI_AUTO) mode->frames = 1;

	if (mode->dpp.x == GGI_AUTO) mode->dpp.x = 
		(GT_SCHEME(mode->graphtype) == GT_TEXT) ? 8 : 1;

	if (mode->dpp.y == GGI_AUTO) mode->dpp.y = 
		(GT_SCHEME(mode->graphtype) == GT_TEXT) ? 8 : 1;

	/* do some checks */

	if (GT_SIZE(mode->graphtype) < 8) {
	
		int align = 8 / GT_SIZE(mode->graphtype);

		if (mode->visible.x % align != 0) {
			mode->visible.x += align-(mode->visible.x % align);
			err--;
		}
		
		if (mode->virt.x % align != 0) {
			mode->virt.x += align-(mode->virt.x % align);
			err--;
		}
	}
	
	if (mode->virt.x < mode->visible.x) {
		mode->virt.x = mode->visible.x;
		err--;
	}

	if (mode->virt.x < mode->visible.x) {
		mode->virt.y = mode->visible.y;
		err--;
	}

	return err;	
}

int GGIgetmode(ggi_visual *vis, ggi_mode *mode)
{
	DPRINT("display-memory: GGIgetmode(%p,%p)\n", vis, mode);

	if (vis==NULL || mode==NULL || LIBGGI_MODE(vis)==NULL)
		return -1;

	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}

int GGIresetmode(ggi_visual *vis)
{
	DPRINT("display-memory: GGIresetmode(%p)\n", vis);

	_GGIfreedbs(vis);

	return 0;
}

int GGIsetflags(ggi_visual *vis,ggi_flags flags)
{
	LIBGGI_FLAGS(vis)=flags;
	return 0;
}
