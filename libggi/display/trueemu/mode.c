/* ------------------------------------------------------------------------ 
 *	mode.c  - part of the TrueEmu target of GGI.
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	This library is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this library; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ggi-dl.h"

#include "trueemu.h"


/*
 * Attempt to get the default framebuffer.
 */

static int do_getmmap(ggi_visual *vis)
{
	int size;

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
	
		trueemuClose(vis);
		
		free(LIBGGI_FB_LINEAR(vis));
		LIBGGI_FB_LINEAR(vis) = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
	}


	/* setup defaults for FB width, height, bpp etc. */

	size = _ggiSetupMode(vis);

	if (size > 0) {
		LIBGGI_FB_LINEAR(vis) = _ggi_malloc(size);

		if (LIBGGI_FB_LINEAR(vis) == NULL) {
			DPRINT("display-trueemu: Failed to mmap a "
				"%dK area.\n", size/1024);
			return -1;
		}
		
		LIBGGI_FB_LINEAR_SIZE(vis) = size;	
	}

	return 0;
}


static int do_loadstub(ggi_visual *vis, ggi_suggest *sug)
{
	if (_ggiOpenDL(vis, sug->name, sug->args) == NULL) {

		fprintf(stderr, "display-trueemu: Unable to open the "
			"library %s (%s).\n", sug->name, sug->args);
		return -1;
	}

	DPRINT("display-trueemu: Loaded %s library.\n", sug->name);

	return 0;
}


static void nuke_directbuffers(ggi_visual *vis)
{
	while (LIBGGI_DB(vis)) {

		ggi_directbuffer *db = LIBGGI_DB(vis);

		LIBGGI_DB(vis) = db->next;

		free(db);
	}
}


static int do_setmode(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);

	ggi_suggest sug;
	int err;

	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);


	/* get mmap */

	if ((err = do_getmmap(vis)) != 0) {
		return err;
	}
	

	/* load libraries */

	strcpy(sug.name, "generic-stubs");
	strcpy(sug.args, "");

	if ((err = do_loadstub(vis, &sug)) != 0) {
		return err;
	}

	sprintf(sug.name, "generic-linear-%d", 
		(LIBGGI_MODE(vis)->graphtype == GT_32BIT) ? 32 : 24);
	strcpy(sug.args, "");

	if ((err = do_loadstub(vis, &sug)) != 0) {
		return err;
	}

	/* Backup the current 2D operations, and override them with our
	 * own (which then call on these backups to do the work).
	 */

	th->mem_opdraw = _ggi_malloc(sizeof(struct ggi_visual_opdraw));

	*th->mem_opdraw = *vis->opdraw;

	vis->opdraw->_drawpixel=_GGIdrawpixel;
	vis->opdraw->_drawhline=_GGIdrawhline;
	vis->opdraw->_drawvline=_GGIdrawvline;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->drawline=GGIdrawline;
	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->drawvline=GGIdrawvline;

	vis->opdraw->putc=GGIputc;
	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->puthline=GGIputhline;
	vis->opdraw->putvline=GGIputvline;
	vis->opdraw->putbox=GGIputbox;

	vis->opdraw->drawbox=GGIdrawbox;
	vis->opdraw->copybox=GGIcopybox;
	vis->opdraw->crossblit=GGIcrossblit;
	vis->opdraw->fillscreen=GGIfillscreen;

	vis->opdraw->setorigin=GGIsetorigin;

	/* Nuke the directbuffer -- allowing applications to directly
	 * read/write our framebuffer is a real killer for performance
	 * (we never know just what changed : therefore at ggiFlush()
	 * time we must blit the whole screen to the parent).
	 */

	nuke_directbuffers(vis);
	 
	DPRINT("display-trueemu: Attempting to setmode on parent "
		"visual...\n");

	return trueemuOpen(vis);
}


int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{ 
	int err;

	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-trueemu: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-trueemu: TE_setmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);

	if ((err = GGIcheckmode(vis, mode)) != 0) {
		return err;
	}

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));
	
	if ((err = do_setmode(vis)) != 0) {
		return err;
	}

	DPRINT("display-trueemu: TE_setmode succeeded.\n", vis, mode);

	return 0;
}


int GGIcheckmode(ggi_visual *vis, ggi_mode *mode)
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


int GGIgetmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-trueemu: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-trueemu: TE_getmode.\n", vis, mode);

	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}


int GGIsetflags(ggi_visual *vis, ggi_flags flags)
{
	LIBGGI_FLAGS(vis) = flags;

	return ggiFlush(vis);
}


int GGIflush(ggi_visual *vis)
{
	TrueemuHook *th = LIBGGI_PRIVATE(vis);
	int err;

	if ((err = trueemuFlush(vis)) < 0) {
		return err;
	}

	return ggiFlush(th->parent);
}
