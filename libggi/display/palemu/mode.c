/* $Id$
***************************************************************************

   Display-palemu: mode management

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

#include <ggi/internal/ggi-dl.h>

#include "palemu.h"


static void _GGI_palemu_freedbs(ggi_visual *vis) 
{
	int i;

	for (i=LIBGGI_PRIVLIST(vis)->num-1; i >= 0; i--) {
		_ggi_db_free(LIBGGI_PRIVBUFS(vis)[i]);
		_ggi_db_del_buffer(LIBGGI_PRIVLIST(vis), i);
	}
}

int GGI_palemu_getapi(ggi_visual *vis, int num, char *apiname, char *arguments)
{
	strcpy(arguments, "");

	switch(num) {

	case 0: strcpy(apiname, "display-palemu");
		return 0;

	case 1: strcpy(apiname, "generic-stubs");
		return 0;

	case 2: strcpy(apiname, "generic-linear-8");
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
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	ph->fb_size = LIBGGI_FB_SIZE(LIBGGI_MODE(vis));
	ph->fb_ptr  = malloc(ph->fb_size);
	
	DPRINT("display-palemu: fb=%p size=%d\n", 
		ph->fb_ptr, ph->fb_size);

	if (ph->fb_ptr == NULL) {
		fprintf(stderr, "display-palemu: Out of memory.\n");
		return -1;
	}

	/* set up direct buffers */

	_ggi_db_add_buffer(LIBGGI_PRIVLIST(vis), _ggi_db_get_new());

	LIBGGI_PRIVBUFS(vis)[0]->type  = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_PRIVBUFS(vis)[0]->frame = 0;
	LIBGGI_PRIVBUFS(vis)[0]->read  = ph->fb_ptr;
	LIBGGI_PRIVBUFS(vis)[0]->write = ph->fb_ptr;
	LIBGGI_PRIVBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_PRIVBUFS(vis)[0]->buffer.plb.stride = 
		(LIBGGI_VIRTX(vis) * GT_SIZE(LIBGGI_GT(vis)) + 7) / 8;
	LIBGGI_PRIVBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

	/* Set up palette */

	if (GT_SCHEME(LIBGGI_GT(vis)) == GT_PALETTE) {
		vis->palette = _ggi_malloc((1 << GT_DEPTH(LIBGGI_GT(vis)))*
					sizeof(ggi_color));
	}

	return 0;
}

static int do_setmode(ggi_visual *vis)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);

	char libname[256], libargs[256];

	int err, id;


	_GGI_palemu_freedbs(vis);

	if ((err = do_dbstuff(vis)) != 0) {
		return err;
	}
	

	/* load libraries */

	for(id=1; GGI_palemu_getapi(vis, id, libname, libargs) == 0; id++) {

		if (_ggiOpenDL(vis, libname, libargs) == NULL) {

			fprintf(stderr, "display-palemu: Error opening "
				" %s (%s) library.\n", libname, libargs);
			return -1;
		}

		DPRINT("Success in loading %s (%s)\n", libname, libargs);
	}


	/* Backup the current 2D operations, and override them with our
	 * own (which then call on these backups to do the work).
	 */

	ph->mem_opdraw = _ggi_malloc(sizeof(struct ggi_visual_opdraw));

	*ph->mem_opdraw = *vis->opdraw;

	vis->opdraw->drawpixel_nc=GGI_palemu_drawpixel_nc;
	vis->opdraw->drawpixel=GGI_palemu_drawpixel;
	vis->opdraw->drawhline_nc=GGI_palemu_drawhline_nc;
	vis->opdraw->drawhline=GGI_palemu_drawhline;
	vis->opdraw->drawvline_nc=GGI_palemu_drawvline_nc;
	vis->opdraw->drawvline=GGI_palemu_drawvline;
	vis->opdraw->drawline=GGI_palemu_drawline;

	vis->opdraw->putc=GGI_palemu_putc;
	vis->opdraw->putpixel_nc=GGI_palemu_putpixel_nc;
	vis->opdraw->putpixel=GGI_palemu_putpixel;
	vis->opdraw->puthline=GGI_palemu_puthline;
	vis->opdraw->putvline=GGI_palemu_putvline;
	vis->opdraw->putbox=GGI_palemu_putbox;

	vis->opdraw->drawbox=GGI_palemu_drawbox;
	vis->opdraw->copybox=GGI_palemu_copybox;
	vis->opdraw->crossblit=GGI_palemu_crossblit;
	vis->opdraw->fillscreen=GGI_palemu_fillscreen;

	vis->opdraw->setorigin=GGI_palemu_setorigin;
	vis->opcolor->setpalvec=GGI_palemu_setpalvec;

	ggiIndicateChange(vis, GGI_CHG_APILIST);

	return 0;
}

int GGI_palemu_setmode(ggi_visual *vis, ggi_mode *mode)
{ 
	int err;

	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-palemu: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-palemu: setmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);

	if ((err = GGI_palemu_checkmode(vis, mode)) != 0) {
		return err;
	}

	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));
	
	if ((err = do_setmode(vis)) != 0) {
		DPRINT("display-palemu: setmode failed (%d).\n", err);
		return err;
	}

	DPRINT("display-palemu: Attempting to setmode on parent "
		"visual...\n");

	if ((err = palemuOpen(vis)) != 0) {
		return err;
	}
	
	DPRINT("display-palemu: setmode succeeded.\n", vis, mode);

	return 0;
}

int GGI_palemu_checkmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-palemu: vis/mode == NULL\n");
		return -1;
	}

	DPRINT("display-palemu: checkmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);


	/* Handle GGI_AUTO */

	if (mode->graphtype == GGI_AUTO) {
		mode->graphtype = GT_8BIT;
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

	    mode->visible.y = mode->virt.y = 400;   /* !!! */
	    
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


	/* check stuff */

	if (mode->graphtype != GT_8BIT) {

		DPRINT("display-palemu: checkmode: graphtype "
			"not supported.\n");
		return -1;
	}

	if ((mode->visible.x != mode->virt.x) ||
	    (mode->visible.y != mode->virt.y)) {

		DPRINT("display-palemu: checkmode: "
			"Larger virtual area not yet supported.\n");
		return -1;
	}

	if (mode->frames != 1) {
		DPRINT("display-palemu: checkmode: "
			"Multible frames not yet supported.\n");
		return -1;
	}

	return 0;
}

int GGI_palemu_getmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-palemu: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-palemu: getmode.\n");

	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}

int GGI_palemu_setflags(ggi_visual *vis, ggi_flags flags)
{
	LIBGGI_FLAGS(vis) = flags;

	return ggiFlush(vis);
}

int GGI_palemu_flush(ggi_visual *vis)
{
	PalemuHook *ph = LIBGGI_PRIVATE(vis);
	int err;

	if ((err = palemuFlush(vis)) < 0) {
		return err;
	}

	return ggiFlush(ph->parent);
}
