/* ------------------------------------------------------------------------ 
 *	mode.c  - part of the MonoText target of GGI.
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
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#include "ggi-dl.h"

#include "monotext.h"


/*
 * Attempt to get the default framebuffer.
 */

static int do_getmmap(ggi_visual *vis)
{
	int size;

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
	
		monotextClose(vis);
		
		free(LIBGGI_FB_LINEAR(vis));
		LIBGGI_FB_LINEAR(vis) = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
	}


	/* setup defaults for FB width, height, bpp etc. */

	size = _ggiSetupMode(vis);

	if (size > 0) {
		LIBGGI_FB_LINEAR(vis) = _ggi_malloc(size);

		if (LIBGGI_FB_LINEAR(vis) == NULL) {
			DPRINT("display-monotext: Failed to mmap a "
				"%dK area.\n", size/1024);
			return -1;
		}
		
		LIBGGI_FB_LINEAR_SIZE(vis) = size;	

		DPRINT("display-monotext: FB=%p (%d bytes)\n", 
			LIBGGI_FB_LINEAR(vis), LIBGGI_FB_LINEAR_SIZE(vis));
	}

	return 0;
}

static int do_loadstub(ggi_visual *vis, ggi_suggest *sug)
{
	if (_ggiOpenDL(vis, sug->name, sug->args) == NULL) {

		fprintf(stderr, "display-monotext: Unable to open the "
			"library %s (%s).\n", sug->name, sug->args);
		return -1;
	}

	DPRINT("display-monotext: Loaded %s library.\n", sug->name);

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
	MonotextHook *mt = LIBGGI_PRIVATE(vis);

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

	sprintf(sug.name, "generic-linear-8");
	strcpy(sug.args, "");

	if ((err = do_loadstub(vis, &sug)) != 0) {
		return err;
	}

	/* Backup the current 2D operations, and override them with our
	 * own (which then call on these backups to do the work).
	 */

	mt->mem_opdraw = _ggi_malloc(sizeof(struct ggi_visual_opdraw));

	*mt->mem_opdraw = *vis->opdraw;

	vis->opdraw->_drawpixel=_GGIdrawpixel;
	vis->opdraw->_drawhline=_GGIdrawhline;
	vis->opdraw->_drawvline=_GGIdrawvline;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->drawline=GGIdrawline;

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

	vis->opcolor->setpalvec=GGIsetpalvec;
	vis->opcolor->getpalvec=GGIgetpalvec;
	vis->opcolor->mapcolor=GGImapcolor;
	vis->opcolor->unmappixel=GGIunmappixel;
	
	/* Nuke the directbuffer -- this forces applications to use
	 * ggiPutBox() which allows us to optimize our things better.
	 */

	nuke_directbuffers(vis);
	 
	DPRINT("display-monotext: Attempting to setmode on parent "
		"visual...\n");

	return monotextOpen(vis);
}

int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{ 
	int err;

	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-monotext: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-monotext: setmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);

	if ((err = GGIcheckmode(vis, mode)) != 0) {
		return err;
	}

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));
	
	if ((err = do_setmode(vis)) != 0) {
		DPRINT("display-monotext: setmode failed (%d).\n", err);
		return err;
	}

	DPRINT("display-monotext: setmode succeeded.\n", vis, mode);

	return 0;
}

static int calc_squish(MonotextHook *mt, ggi_mode *mode, 
			int target_width, int target_height)
{
	int sq_x, sq_y;

	target_width  *= mt->accuracy.x;
	target_height *= mt->accuracy.y;

#if 0   /* Preliminary mode-improvement code */
	while ((mode->visible.x % target_width)  != 0) mode->visible.x++;
	while ((mode->visible.y % target_height) != 0) mode->visible.y++;
	mode->virt.x = mode->visible.x;
	mode->virt.y = mode->visible.y;
#endif

	if (((mode->visible.x % target_width)  != 0) ||
	    ((mode->visible.y % target_height) != 0)) {
	
		DPRINT("display-monotext: visible size is not a multible "
			"of the target size.\n");
		return -1;
	}
	
	sq_x = mode->visible.x / target_width;
	sq_y = mode->visible.y / target_height;

	if ((sq_x <= 0) || (sq_y <= 0)) {
	
		DPRINT("display-monotext: visible size is not a multible "
			"of the target size.\n");
		return -1;
	}

	mt->squish.x = sq_x;
	mt->squish.y = sq_y;

	return 0;
}

int GGIcheckmode(ggi_visual *vis, ggi_mode *mode)
{
	MonotextHook *mt = LIBGGI_PRIVATE(vis);

	int target_width  = 80;  /* query target ??? */
	int target_height = 25;


	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-monotext: vis/mode == NULL\n");
		return -1;
	}

	DPRINT("display-monotext: checkmode %dx%d (gt=%d)\n",
		mode->visible.x, mode->visible.y, mode->graphtype);


	/* Handle GGI_AUTO */

	if (mode->graphtype == GGI_AUTO) {

		mode->graphtype = GT_8BIT;
	}

	if ((mode->visible.x == GGI_AUTO) &&
	    (mode->virt.x    == GGI_AUTO)) {

	    mode->visible.x = mode->virt.x = target_width * mt->accuracy.x;
	    
	} else if (mode->virt.x == GGI_AUTO) {

	    mode->virt.x = mode->visible.x;

	} else if ((mode->visible.x == GGI_AUTO) ||
		   (mode->visible.x > mode->virt.x)) {

	    mode->visible.x = mode->virt.x;
	}

	if ((mode->visible.y == GGI_AUTO) &&
	    (mode->virt.y == GGI_AUTO)) {

	    mode->visible.y = mode->virt.y = target_height * mt->accuracy.y;
	    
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

		DPRINT("display-monotext: checkmode: graphtype "
			"not supported.\n");
		return -1;
	}

	if ((mode->visible.x != mode->virt.x) ||
	    (mode->visible.y != mode->virt.y)) {

		DPRINT("display-monotext: checkmode: "
			"Larger virtual area not yet supported.\n");
		return -1;
	}

	if (calc_squish(mt, mode, target_width, target_height) < 0) {
		return -1;
	}

	if (((mode->visible.x / mt->accuracy.x / mt->squish.x) != 
		target_width) || 
	    ((mode->visible.y / mt->accuracy.y / mt->squish.y) != 
		target_height)) {

		DPRINT("display-monotext: checkmode: "
			"visible size not supported.");
		return -1;
	}

	return 0;
}

int GGIgetmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL) || (LIBGGI_MODE(vis) == NULL)) {
		DPRINT("display-monotext: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-monotext: getmode.\n");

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
	MonotextHook *mt = LIBGGI_PRIVATE(vis);
	int err;

	if ((err = monotextFlush(vis)) < 0) {
		return err;
	}

	return ggiFlush(mt->parent);
}
