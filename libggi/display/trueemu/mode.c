/* $Id$
***************************************************************************

   Display-trueemu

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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <ggi/internal/ggi-dl.h>

#include "trueemu.h"

#include "../common/pixfmt-setup.inc"


static void _GGI_trueemu_freedbs(ggi_visual *vis) 
{
	int i;

	for (i=LIBGGI_PRIVLIST(vis)->num-1; i >= 0; i--) {
		_ggi_db_free(LIBGGI_PRIVBUFS(vis)[i]);
		_ggi_db_del_buffer(LIBGGI_PRIVLIST(vis), i);
	}
}

int GGI_trueemu_getapi(ggi_visual *vis, int num, char *apiname, char *arguments)
{
	strcpy(arguments, "");

	switch(num) {

	case 0: strcpy(apiname, "display-trueemu");
		return 0;

	case 1: strcpy(apiname, "generic-stubs");
		return 0;

	case 2: sprintf(apiname, "generic-linear-%d", 
			GT_SIZE(LIBGGI_GT(vis)));
		return 0;

	case 3: strcpy(apiname, "generic-color");
		return 0;
	}

	return -1;
}


/*
 * Attempt to get the default framebuffer.
 */

static int do_dbstuff(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);

	th->fb_size = LIBGGI_FB_SIZE(LIBGGI_MODE(vis));
	th->fb_ptr  = _ggi_malloc(th->fb_size);
	
	DPRINT("display-trueemu: FB ptr=%p size=%d\n", 
		th->fb_ptr, th->fb_size);

	setup_pixfmt(LIBGGI_PIXFMT(vis), LIBGGI_MODE(vis)->graphtype);
	
	/* set up direct buffers */

	_ggi_db_add_buffer(LIBGGI_PRIVLIST(vis), _ggi_db_get_new());

	LIBGGI_PRIVBUFS(vis)[0]->type  = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_PRIVBUFS(vis)[0]->frame = 0;
	LIBGGI_PRIVBUFS(vis)[0]->read  = th->fb_ptr;
	LIBGGI_PRIVBUFS(vis)[0]->write = th->fb_ptr;
	LIBGGI_PRIVBUFS(vis)[0]->layout = blPixelLinearBuffer;

	LIBGGI_PRIVBUFS(vis)[0]->buffer.plb.stride = 
		(LIBGGI_VIRTX(vis) * GT_SIZE(LIBGGI_GT(vis)) + 7) / 8;
	LIBGGI_PRIVBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

	return 0;
}


static int do_setmode(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);

	char libname[256], libargs[256];

	int err, id;


	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);


	_GGI_trueemu_freedbs(vis);

	if ((err = do_dbstuff(vis)) != 0) {
		return err;
	}
	

	/* load libraries */

	for(id=1; GGI_trueemu_getapi(vis, id, libname, libargs) == 0; id++) {

		if (_ggiOpenDL(vis, libname, libargs) == NULL) {

			fprintf(stderr,"display-tryeeny: Error opening the "
				"%s (%s) library.\n", libname, libargs);
			return -1;
		}

		DPRINT("Success in loading %s (%s)\n", libname, libargs);
	}


	/* Backup the current 2D operations, and override them with our
	 * own (which then call on these backups to do the work).
	 */

	th->mem_opdraw = _ggi_malloc(sizeof(struct ggi_visual_opdraw));

	*th->mem_opdraw = *vis->opdraw;

	vis->opdraw->drawpixel_nc=GGI_trueemu_drawpixel_nc;
	vis->opdraw->drawpixel=GGI_trueemu_drawpixel;
	vis->opdraw->drawhline_nc=GGI_trueemu_drawhline_nc;
	vis->opdraw->drawhline=GGI_trueemu_drawhline;
	vis->opdraw->drawvline_nc=GGI_trueemu_drawvline_nc;
	vis->opdraw->drawvline=GGI_trueemu_drawvline;
	vis->opdraw->drawline=GGI_trueemu_drawline;

	vis->opdraw->putc=GGI_trueemu_putc;
	vis->opdraw->putpixel_nc=GGI_trueemu_putpixel_nc;
	vis->opdraw->putpixel=GGI_trueemu_putpixel;
	vis->opdraw->puthline=GGI_trueemu_puthline;
	vis->opdraw->putvline=GGI_trueemu_putvline;
	vis->opdraw->putbox=GGI_trueemu_putbox;

	vis->opdraw->drawbox=GGI_trueemu_drawbox;
	vis->opdraw->copybox=GGI_trueemu_copybox;
	vis->opdraw->crossblit=GGI_trueemu_crossblit;
	vis->opdraw->fillscreen=GGI_trueemu_fillscreen;

	vis->opdraw->setorigin=GGI_trueemu_setorigin;

	ggiIndicateChange(vis, GGI_CHG_APILIST);

	DPRINT("display-trueemu: Attempting to setmode on parent "
		"visual...\n");

	return trueemuOpen(vis);
}


int GGI_trueemu_setmode(ggi_visual *vis, ggi_mode *mode)
{ 
	int err;

	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-trueemu: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-trueemu: TE_setmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);

	if ((err = GGI_trueemu_checkmode(vis, mode)) != 0) {
		return err;
	}

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));
	
	if ((err = do_setmode(vis)) != 0) {
		return err;
	}

	DPRINT("display-trueemu: TE_setmode succeeded.\n", vis, mode);

	return 0;
}


int GGI_trueemu_checkmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-trueemu: vis/mode == NULL\n");
		return -1;
	}

	DPRINT("display-trueemu: TE_checkmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);

	/* Handle GGI_AUTO */

	if (GT_SCHEME(mode->graphtype) == GT_AUTO) {
		mode->graphtype |= GT_TRUECOLOR;
	}

	if (GT_DEPTH(mode->graphtype) == GT_AUTO) {
		mode->graphtype |= 24;
	}

	if (GT_SIZE(mode->graphtype) == GT_AUTO) {
		mode->graphtype |= 24 << GT_SIZE_SHIFT;
	}

	if ((mode->visible.x == GGI_AUTO) &&
	    (mode->virt.x    == GGI_AUTO)) {

	    mode->visible.x = mode->virt.x = 640;  /* !!! */
	    
	} else if (mode->virt.x == GGI_AUTO) {

	    mode->virt.x = mode->visible.x;

	} else if ((mode->visible.x == GGI_AUTO) ||
		   (mode->visible.x > mode->virt.x)) {

	    mode->visible.x = mode->virt.x;
	}

	if ((mode->visible.y == GGI_AUTO) &&
	    (mode->virt.y == GGI_AUTO)) {

	    mode->visible.y = mode->virt.y = 480;  /* !!! */
	    
	} else if (mode->virt.y == GGI_AUTO) {

	    mode->virt.y = mode->visible.y;

	} else if ((mode->visible.y == GGI_AUTO) ||
		   (mode->visible.y > mode->virt.y)) {

	    mode->visible.y = mode->virt.y;
	}

	if (mode->dpp.x == GGI_AUTO) {
		mode->dpp.x = 1;
	}

	if (mode->dpp.y == GGI_AUTO) {
		mode->dpp.y = mode->dpp.x;
	}

	if ((sint32) mode->frames == GGI_AUTO) {
		mode->frames = 1;
	}

	/* do some checks */

	if (GT_SCHEME(mode->graphtype) != GT_TRUECOLOR) {

		DPRINT("display-trueemu: graphtype "
			"not supported (scheme not truecolor).\n");
		return -1;
	}

	if (GT_DEPTH(mode->graphtype) != 24) {

		DPRINT("display-trueemu: graphtype "
			"not supported (depth not 24).\n");
		return -1;
	}

	if ((GT_SIZE(mode->graphtype) != 24) &&
	    (GT_SIZE(mode->graphtype) != 32)) {

		DPRINT("display-trueemu: graphtype "
			"not supported (access not 24 or 32).\n");
		return -1;
	}

	return 0;
}


int GGI_trueemu_getmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-trueemu: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-trueemu: TE_getmode.\n", vis, mode);

	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}


int _GGI_trueemu_resetmode(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);

	if (th == NULL)
		return -1;

	if (th->fb_ptr != NULL) {
		trueemuClose(vis);
		free(th->fb_ptr); 
		th->fb_ptr = NULL;
	}

	if (th->parent != NULL) {
		ggiClose(th->parent);
		th->parent = NULL;
	}

	free(th);
	LIBGGI_PRIVATE(vis) = NULL;

	return 0;
}


int GGI_trueemu_setflags(ggi_visual *vis, ggi_flags flags)
{
	LIBGGI_FLAGS(vis) = flags;

	return ggiFlush(vis);
}


int GGI_trueemu_flush(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);
	int err;

	if ((err = trueemuFlush(vis)) < 0) {
		return err;
	}

	return ggiFlush(th->parent);
}
