/* ------------------------------------------------------------------------ 
 *	mode.c  :  Display-FBDEV
 * ------------------------------------------------------------------------
 *
 *	Copyright (c) 1998  Andrew Apted  <andrew@ggi-project.org>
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

#include <ggi/libggi.h>

#include "ggi-dl.h"
#include "internal.h"
#include "debug.h"

#include "fbdev.h"


static int do_trymmap(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	int size;

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
		munmap(LIBGGI_FB_LINEAR(vis), LIBGGI_FB_LINEAR_SIZE(vis));
		LIBGGI_FB_LINEAR(vis) = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
	}

        /* setup defaults for FB width, height, bpp etc. */
	
	size = _ggiSetupMode(vis);

	DPRINT("display-fbdev: Calculated size=%d\n", size);

	if (size > 0) {

		LIBGGI_FB_LINEAR_SIZE(vis) = size;
	
		LIBGGI_FB_LINEAR(vis) = ff->fb_ptr = mmap(NULL, 
			LIBGGI_FB_LINEAR_SIZE(vis), PROT_READ | PROT_WRITE, 
			MAP_SHARED, LIBGGI_FD(vis), 0);

		DPRINT("display-fbdev: FB=%p\n", LIBGGI_FB_LINEAR(vis));

		if (LIBGGI_FB_LINEAR(vis) == (void *)(-1)) {
			LIBGGI_FB_LINEAR(vis) = NULL;
			LIBGGI_FB_LINEAR_SIZE(vis) = 0;

			return -1;
		}
	}

	return 0;
}


static int do_setmode(ggi_visual *vis)
{
	int err;

	char *libname;


	switch (LIBGGI_MODE(vis)->graphtype) {
		case GT_1BIT:  libname = "generic-linear-1";  break;
		case GT_4BIT:  libname = "generic-linear-4";  break;
		case GT_8BIT:  libname = "generic-linear-8";  break;
		case GT_16BIT: libname = "generic-linear-16"; break;
		case GT_24BIT: libname = "generic-linear-24"; break;
		case GT_32BIT: libname = "generic-linear-32"; break;

		case GT_TEXT16: libname = "generic-text-16";  break;

		default:
			fprintf(stderr, "display-fbdev: Unsupported mode "
				"(0x%02x).\n", LIBGGI_MODE(vis)->graphtype);
			return -1;
	}

	err = do_trymmap(vis); if (err) {
		return err;
	}

	err = (_ggiOpenDL(vis, "generic-stubs", "") == NULL); if (err) {
	
		fprintf(stderr,"display-fbdev: Can't load the "
			"generic-stubs library\n");
		return -1;
	}
	
	if (_ggiOpenDL(vis, libname, "") == NULL) {

		fprintf(stderr, "display-fbdev: Couldn't load the "
			"%s library.\n", libname);
		return -1;
	}

	vis->op2d->setsplitline = GGIsetsplitline;
	vis->op2d->setorigin    = GGIsetorigin;

	vis->opcolor->setpalvec  = GGIsetpalvec;
	vis->opcolor->getpalvec  = GGIgetpalvec;

	/* !!! This is a hack */
	if (LIBGGI_MODE(vis)->graphtype != GT_TEXT16) {
		vis->opcolor->mapcolor   = GGImapcolor;
		vis->opcolor->unmappixel = GGIunmappixel;
	}

	DPRINT("display-fbdev: do_setmode SUCCESS\n");

	return 0;
}


int fbdev_framebuf_open(ggi_visual *vis)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	ff->fb_fd = open(ff->devfilename, O_RDWR);

	if (ff->fb_fd < 0) {
		fprintf(stderr, "display-fbdev: Couldn't open "
			"framebuffer device.\n");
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

        if ((err = GGIcheckmode(vis, mode)) != 0) {
		return err;
	}

	if (LIBGGI_FB_LINEAR(vis) != NULL) {
		munmap(LIBGGI_FB_LINEAR(vis), LIBGGI_FB_LINEAR_SIZE(vis));
		LIBGGI_FB_LINEAR(vis) = NULL;
		LIBGGI_FB_LINEAR_SIZE(vis) = 0;
	}


	DPRINT("display-fbdev: setmode %dx%d#%dx%d[0x%02x]\n",
		mode->visible.x, mode->visible.y,
		mode->virt.x, mode->virt.y, mode->graphtype);

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));

	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);

	
	/* setup VT, framebuffer, and mmapping */

	ff->kbd_fd = vtswitch_open(vis); if (ff->kbd_fd < 0) {
		return ff->kbd_fd;
	}

	if (fbdev_framebuf_open(vis) != 0) {
		vtswitch_close(vis);
		return -1;
	}

	if (do_setmode(vis) != 0) {
		fbdev_framebuf_close(vis);
		vtswitch_close(vis);
		return -1;
	}


	/* setup input devices */

	fbdev_init_keyboard(vis, ff->kbd_fd);
	ff->mouse_fd = fbdev_init_mouse(vis, ff->mousetypename);


	DPRINT("display-fbdev: setmode Success.\n");

	return 0;
}


int GGIcheckmode(ggi_visual *vis, ggi_mode *mode)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	struct fb_fix_screeninfo fb_fix;
	struct fb_var_screeninfo fb_var;

	int already_open=0;


	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-fbdev: vis/mode == NULL\n");
		return -1;
	}

        DPRINT("display-fbdev: checkmode %dx%d#%dx%d[0x%02x]\n",
		mode->visible.x, mode->visible.y,
		mode->virt.x, mode->virt.y, mode->graphtype);


	/* Read information about framebuffer */

	if (ff->fb_fd >= 0) {
		already_open = 1;
	}

	if (! already_open && (fbdev_framebuf_open(vis) < 0)) {
		return -1;
	}

	if (ioctl(ff->fb_fd, FBIOGET_FSCREENINFO, &fb_fix) < 0) {
		perror("display-fbdev: FSCREENINFO");
		return -1;
	}

	if (ioctl(ff->fb_fd, FBIOGET_VSCREENINFO, &fb_var) < 0) {
		perror("display-fbdev: VSCREENINFO");
		return -1;
	}

	if (! already_open) {
		fbdev_framebuf_close(vis);
	}

	
	/* Handle GGI_AUTO */

	if (mode->graphtype == GGI_AUTO)

	switch (fb_fix.type) {

		case FB_TYPE_PACKED_PIXELS:

		switch (fb_var.bits_per_pixel) {
			case  1: mode->graphtype = GT_1BIT;  break;
			case  4: mode->graphtype = GT_4BIT;  break;
			case  8: mode->graphtype = GT_8BIT;  break;
			case 16: mode->graphtype = GT_16BIT; break;
			case 24: mode->graphtype = GT_24BIT; break;
			case 32: mode->graphtype = GT_32BIT; break;

			default:
				fprintf(stderr, "display-fbdev: fb "
					"type (bpp=%d) not supported.\n",
					fb_var.bits_per_pixel);
				return -1;
		}
		break;

		case FB_TYPE_VGA_TEXT:
			mode->graphtype = GT_TEXT16; 
			break;
		
		default:
			fprintf(stderr, "display-fbdev: fb type (type=%d) "
				"not supported.\n", fb_fix.type);
			return -1;
	}

	if ((mode->visible.x == GGI_AUTO) &&
	    (mode->virt.x    == GGI_AUTO)) {

	    mode->visible.x = mode->virt.x = fb_var.xres;
	    
	} else if (mode->virt.x == GGI_AUTO) {

	    mode->virt.x = mode->visible.x;

	} else if ((mode->visible.x == GGI_AUTO) ||
		   (mode->visible.x > mode->virt.x)) {

	    mode->visible.x = mode->virt.x;
	}

	if ((mode->visible.y == GGI_AUTO) &&
	    (mode->virt.y == GGI_AUTO)) {

	    mode->visible.y = mode->virt.y = fb_var.yres;
	    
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


	/* Now check stuff */

	if ((mode->dpp.x != 1) || (mode->dpp.y != 1)) {
		DPRINT("display-fbdev: checkmode: Bad DPP.\n");
		return -1;
	}

	if (mode->frames != 1) {
		DPRINT("display-fbdev: checkmode: Bad NR Frames.\n");
		return -1;
	}

	if ((mode->visible.x <= 0) || (mode->visible.y <= 0) ||
	    (mode->virt.x    <= 0) || (mode->virt.y    <= 0)) {
		DPRINT("display-fbdev: checkmode: Bad Geometry.\n");
		return -1;
	}

	return 0;
}


int GGIgetmode(ggi_visual *vis, ggi_mode *mode)
{
	fbdev_hook *ff = LIBGGI_PRIVATE(vis);

	if ((vis == NULL) || (mode == NULL)) {
		DPRINT("display-fbdev: vis/mode == NULL\n");
		return -1;
	}
	
	DPRINT("display-fbdev: getmode\n");
	
	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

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
}
