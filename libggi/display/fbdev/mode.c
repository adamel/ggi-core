/* ------------------------------------------------------------------------ 
 *	mode.c  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew.apted@ggi-project.org>
 *
 *	This library is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU Library General Public
 *	License as published by the Free Software Foundation; either
 *	version 2, or (at your option) any later version.
 *
 *	You should have received a copy of the GNU Library General
 *	Public License along with this program; see the file
 *	COPYING.LGPL.  If not, write to the Free Software Foundation,
 *	Inc., 59 Temple Place - Suite 330, Boston, MA 02111-1307, USA
 *
 * ------------------------------------------------------------------------
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#include <sys/ioctl.h>
#include <sys/mman.h>

#include <linux/fb.h>
#include <linux/vt.h>
#include <linux/kd.h>

#include "ggi-dl.h"

#include "fbdev.h"


#define FB_KLUDGE_FONTX  8
#define FB_KLUDGE_FONTY  16


static void _GGIfreedbs(ggi_visual *vis) 
{
	int i;

	for (i=LIBGGI_APPLIST(vis)->num-1; i >= 0; i--) {
		_ggi_db_free(LIBGGI_APPBUFS(vis)[i]);
		_ggi_db_del_buffer(LIBGGI_APPLIST(vis), i);
	}
}

int GGIgetapi(ggi_visual *vis, int num, char *apiname, char *arguments)
{
	strcpy(arguments, "");

	switch(num) {

	case 0: strcpy(apiname, "display-fbdev");
		return 0;

	case 1: strcpy(apiname, "generic-stubs");
		return 0;

	case 2: strcpy(apiname, "generic-color");
		return 0;

	case 3: if (GT_SCHEME(LIBGGI_GT(vis)) == GT_TEXT) {
			sprintf(apiname, "generic-text-%d",
				GT_SIZE(LIBGGI_GT(vis)));
			return 0;
		} 
		
		sprintf(apiname, "generic-linear-%d", 
			GT_SIZE(LIBGGI_GT(vis)));
		return 0;
	}

	return -1;
}

static int do_getmmap(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	ggi_mode *m = LIBGGI_MODE(vis);

	ggi_graphtype gt;


        /* calculate framebuffer size */
	
	ff->fb_size = m->virt.x * m->virt.y;
	ff->fb_size = (ff->fb_size * GT_SIZE(m->graphtype) + 7) / 8;
	ff->mmap_size = (ff->fb_size + 0x0fff) & ~0x0fff;
	
	DPRINT("display-fbdev: Calculated size=%d\n", ff->fb_size);

	ff->fb_ptr = mmap(NULL, ff->mmap_size, PROT_READ | PROT_WRITE, 
			  MAP_SHARED, LIBGGI_FD(vis), 0);

	DPRINT("display-fbdev: FB_PTR=%p\n", ff->fb_ptr);

	if (ff->fb_ptr == (void *)(-1)) {
		ff->fb_ptr = NULL;
		return -1;
	}


	/* set up pixel format */

	gt = LIBGGI_MODE(vis)->graphtype;

	LIBGGI_PIXFMT(vis)->size  = GT_SIZE(gt);
	LIBGGI_PIXFMT(vis)->depth = GT_DEPTH(gt);

	switch (GT_SCHEME(gt)) {

	case GT_PALETTE:
	case GT_GREYSCALE:
		LIBGGI_PIXFMT(vis)->clut_mask = (1 << GT_DEPTH(gt)) - 1;
		break;

	case GT_TRUECOLOR:
		DPRINT("fbdev: RGB %d:%d:%d offsets %d:%d:%d\n",
		ff->orig_var.red.length, ff->orig_var.green.length,
		ff->orig_var.blue.length, ff->orig_var.red.offset,
		ff->orig_var.green.offset, ff->orig_var.blue.offset);

		LIBGGI_PIXFMT(vis)->red_mask =
			((1 << ff->orig_var.red.length) - 1) << 
			ff->orig_var.red.offset;
			
		LIBGGI_PIXFMT(vis)->green_mask =
			((1 << ff->orig_var.green.length) - 1) << 
			ff->orig_var.green.offset;
			
		LIBGGI_PIXFMT(vis)->blue_mask =
			((1 << ff->orig_var.blue.length) - 1) << 
			ff->orig_var.blue.offset;
		break;

	case GT_TEXT:
		/* !!! Assumes VGA text (native endian too) */
		LIBGGI_PIXFMT(vis)->texture_mask = 0x00ff;
		LIBGGI_PIXFMT(vis)->fg_mask = 0x0f00;
		LIBGGI_PIXFMT(vis)->bg_mask = 0xf000;
		break;
	}

	/* set up direct buffers */

	_ggi_db_add_buffer(LIBGGI_APPLIST(vis), _ggi_db_get_new());

	LIBGGI_APPBUFS(vis)[0]->type  = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_APPBUFS(vis)[0]->frame = 0;
	LIBGGI_APPBUFS(vis)[0]->read  = ff->fb_ptr;
	LIBGGI_APPBUFS(vis)[0]->write = ff->fb_ptr;
	LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride = ff->orig_fix.line_length;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

	return 0;
}


static int do_setmode(ggi_visual *vis)
{
	int err, id;

	char libname[256], libargs[256];

	ggi_graphtype gt;


	err = do_getmmap(vis); if (err) {
		return err;
	}

	for(id=1; GGIgetapi(vis, id, libname, libargs) == 0; id++) {

		if (_ggiOpenDL(vis, libname, libargs) == NULL) {

			fprintf(stderr,"display-fbdev: Error opening the "
				"%s (%s) library.\n", libname, libargs);
			return -1;
		}

		DPRINT("Success in loading %s (%s)\n", libname, libargs);
	}

	/* set up palette */

	gt = LIBGGI_GT(vis);

	if ((GT_SCHEME(gt) == GT_PALETTE) || (GT_SCHEME(gt) == GT_TEXT)) {

	    	int nocols = 1 << GT_DEPTH(gt);

		vis->palette = _ggi_malloc(nocols * sizeof(ggi_color));

		vis->opcolor->setpalvec = GGIsetpalvec;
	}
	
	vis->opdraw->setorigin  = GGIsetorigin;

	ggiIndicateChange(vis, GGI_CHG_APILIST);

	DPRINT("display-fbdev: do_setmode SUCCESS\n");

	return 0;
}


int fbdev_framebuf_open(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	ff->fb_fd = open(ff->devicetype, O_RDWR);

	if (ff->fb_fd < 0) {
		fprintf(stderr, "display-fbdev: Couldn't open "
			"framebuffer device %s: %s\n", ff->devicetype,
			strerror(errno));
		return -1;
	}

	if ((ioctl(ff->fb_fd, FBIOGET_FSCREENINFO, &ff->orig_fix) < 0) ||
	    (ioctl(ff->fb_fd, FBIOGET_VSCREENINFO, &ff->orig_var) < 0)) {
		perror("display-fbdev: GET_SCREENINFO");
		close(ff->fb_fd);
		ff->fb_fd = -1;
		return -1;
	}

	LIBGGI_FD(vis) = ff->fb_fd;

	return 0;
}


void fbdev_framebuf_close(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	close(ff->fb_fd);

	ff->fb_fd = -1;
	LIBGGI_FD(vis) = -1;
}


int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{ 
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	int err;

	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-fbdev: vis/mode == NULL\n");
		return -1;
	}

        if ((err = ggiCheckMode(vis, mode)) != 0) {
		return err;
	}

	_GGIfreedbs(vis);

	if (ff->fb_ptr != NULL) {
		munmap(ff->fb_ptr, ff->mmap_size);
		ff->fb_ptr = NULL;
	}
	

	DPRINT("display-fbdev: setmode %dx%d#%dx%d[0x%02x]\n",
		mode->visible.x, mode->visible.y,
		mode->virt.x, mode->virt.y, mode->graphtype);

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));

	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);

	
	/* setup VT, framebuffer, and mmapping */

	if (fbdev_framebuf_open(vis) != 0) {
		return -1;
	}

	err = vtswitch_open(vis); if (err < 0) {
		fbdev_framebuf_close(vis);
		return err;
	}

	fbdev_save_palette(vis);

	if (do_setmode(vis) != 0) {
		fbdev_framebuf_close(vis);
		vtswitch_close(vis);
		return -1;
	}


	/* setup input devices */

	keyboard_init(vis);
	mouse_init(vis, FBDEV_PRIV(vis)->mousetype);


	DPRINT("display-fbdev: setmode Success.\n");

	return 0;
}


void _GGIresetmode(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	if (ff->fb_ptr != NULL) {
		munmap(ff->fb_ptr, ff->mmap_size);
		ff->fb_ptr = NULL;
	}

	if (ff->fb_fd >= 0) {
		fbdev_restore_palette(vis);
		fbdev_framebuf_close(vis);
	}

	if (LIBGGI_SELECT_FD(vis) >= 0) {
		keyboard_exit(vis);
		mouse_exit(vis);

		vtswitch_close(vis);

		LIBGGI_SELECT_FD(vis) = -1;
	}
}


int GGIcheckmode(ggi_visual *vis, ggi_mode *mode)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);


	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-fbdev: vis/mode == NULL\n");
		return -1;
	}

        DPRINT("display-fbdev: checkmode %dx%d#%dx%d[0x%02x]\n",
		mode->visible.x, mode->visible.y,
		mode->virt.x, mode->virt.y, mode->graphtype);

	
	/* Read framebuffer info */
	
	if (ff->fb_fd < 0) {
		fbdev_framebuf_open(vis);
		fbdev_framebuf_close(vis);
	}
	

	/* Handle GGI_AUTO */

	if (mode->graphtype == GGI_AUTO)

	switch (ff->orig_fix.type) {

		case FB_TYPE_PACKED_PIXELS:

		switch (ff->orig_var.bits_per_pixel) {
			case  1: mode->graphtype = GT_1BIT;  break;
			case  4: mode->graphtype = GT_4BIT;  break;
			case  8: mode->graphtype = GT_8BIT;  break;
			case 15: mode->graphtype = GT_15BIT; break;
			case 16: mode->graphtype = GT_16BIT; break;
			case 24: mode->graphtype = GT_24BIT; break;
			case 32: mode->graphtype = GT_32BIT; break;

			default:
				fprintf(stderr, "display-fbdev: fb "
					"type (bpp=%d) not supported.\n",
					ff->orig_var.bits_per_pixel);
				return -1;
		}
		break;

#ifdef FB_TYPE_TEXT
		case FB_TYPE_TEXT:
			mode->graphtype = GT_TEXT16; 
			break;
#endif
		default:
			fprintf(stderr, "display-fbdev: fb type (type=%d) "
				"not supported.\n", ff->orig_fix.type);
			return -1;
	}

	if ((mode->visible.x == GGI_AUTO) &&
	    (mode->virt.x    == GGI_AUTO)) {

	    mode->visible.x = mode->virt.x = 
	     (GT_SCHEME(mode->graphtype) == GT_TEXT) ?
	     	ff->orig_var.xres / FB_KLUDGE_FONTX :
		ff->orig_var.xres;
	    
	} else if (mode->virt.x == GGI_AUTO) {

	    mode->virt.x = mode->visible.x;

	} else if ((mode->visible.x == GGI_AUTO) ||
		   (mode->visible.x > mode->virt.x)) {

	    mode->visible.x = mode->virt.x;
	}

	if ((mode->visible.y == GGI_AUTO) &&
	    (mode->virt.y == GGI_AUTO)) {

	    mode->visible.y = mode->virt.y =
	     (GT_SCHEME(mode->graphtype) == GT_TEXT) ?
	     	ff->orig_var.yres / FB_KLUDGE_FONTY :
		ff->orig_var.yres;
	    
	} else if (mode->virt.y == GGI_AUTO) {

	    mode->virt.y = mode->visible.y;

	} else if ((mode->visible.y == GGI_AUTO) ||
		   (mode->visible.y > mode->virt.y)) {

	    mode->visible.y = mode->virt.y;
	}

	if (mode->dpp.x == GGI_AUTO) {
		mode->dpp.x = (GT_SCHEME(mode->graphtype) == GT_TEXT) ?
		     FB_KLUDGE_FONTX : 1;
	}

	if (mode->dpp.y == GGI_AUTO) {
		mode->dpp.y = (GT_SCHEME(mode->graphtype) == GT_TEXT) ?
		     FB_KLUDGE_FONTY : 1;
	}

	if ((sint32) mode->frames == GGI_AUTO) {
		mode->frames = 1;
	}


	/* Now check stuff */

#if 0 /* !!!! */
	if ((mode->dpp.x != 1) || (mode->dpp.y != 1)) {
		DPRINT("display-fbdev: checkmode: Bad DPP.\n");
		return -1;
	}
#endif

	if (mode->frames != 1) {
		DPRINT("display-fbdev: checkmode: Frames > 1 not yet "
			"implemented.\n");
		return -1;
	}

	if ((mode->visible.x <= 0) || (mode->visible.y <= 0) ||
	    (mode->virt.x    <= 0) || (mode->virt.y    <= 0)) {
		DPRINT("display-fbdev: checkmode: Bad Geometry.\n");
		return -1;
	}

	if ((mode->visible.x*mode->dpp.x != ff->orig_var.xres) || 
	    (mode->visible.y*mode->dpp.y != ff->orig_var.yres) ||
	    (mode->virt.x*mode->dpp.x    != ff->orig_var.xres) || 
	    (mode->virt.y*mode->dpp.y    != ff->orig_var.yres)) {
		DPRINT("display-fbdev: checkmode: This version is unable to switch modes.\n");
		return -1;
	}

	return 0;
}


int GGIgetmode(ggi_visual *vis, ggi_mode *mode)
{
	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-fbdev: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-fbdev: getmode\n");
	
	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}


int GGIsetflags(ggi_visual *vis, ggi_flags flags)
{
	LIBGGI_FLAGS(vis) = flags;

	return 0;
}


void handle_switched_away(ggi_visual *vis)
{
	/* Nothing to do.  
	 * Fbcon will take care of the hardware for us
	 */
}


void handle_switched_back(ggi_visual *vis)
{
	/* Nothing to do.  
	 * Fbcon will take care of the hardware for us
	 */

	/* !!! fbdev_need_redraw=1 */
}
