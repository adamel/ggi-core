/* 
   LibGGI GLIDE target - Mode management.

   Copyright (C) 1997-1998 Jon Taylor	[taylorj@ecs.csus.edu]
   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]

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
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <signal.h>
#include <string.h>

#include "ggi-dl.h"
#include "glidevisual.h"

extern void _GGIfreedbs(ggi_visual *vis);

int GGIflush(ggi_visual *vis)
{
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);

	DPRINT_MISC("buffer = %d, x_start = %d, y_start = %d\n"
		    "  src_format = %d, width = %d, height = %d,\n"
		    "  stride_in_bytes = %d, data = %p\n", 
		    glidehook->buffer, glidehook->x_start, glidehook->y_start, 
		    glidehook->src_format, glidehook->width, glidehook->height, 
		    glidehook->stride_in_bytes, glidehook->data);
	
	
	grLfbWriteRegion(glidehook->buffer, glidehook->x_start, 
			 glidehook->y_start, glidehook->src_format,
			 glidehook->width, glidehook->height, 
			 glidehook->stride_in_bytes, glidehook->data);
	
	return 0;
}

static int do_getmmap(ggi_visual *vis)
{
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);
	int size = LIBGGI_FB_SIZE(LIBGGI_MODE(vis));
	
	glidehook->data = malloc(size);
	
	DPRINT("display-glide: fb=%p size=%d\n", glidehook->data, size);
	
	if (glidehook->data == NULL)
	{
		fprintf(stderr, "display-glide: Out of memory\n");
		return -1;
	}
	
	/* Set up direct buffers */
	
	_ggi_db_add_buffer(LIBGGI_APPLIST(vis), _ggi_db_get_new());
	
	LIBGGI_APPBUFS(vis)[0]->type = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_APPBUFS(vis)[0]->frame = 0;
	LIBGGI_APPBUFS(vis)[0]->read = glidehook->data;
	LIBGGI_APPBUFS(vis)[0]->write = glidehook->data;
	LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride
		= glidehook->stride_in_bytes;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);
	   
	/* Set up palette */
	
	if (GT_SCHEME(LIBGGI_GT(vis)) == GT_PALETTE) 
	{
		vis->palette = _ggi_malloc((1 << GT_DEPTH(LIBGGI_GT(vis))) *
					   sizeof(ggi_color));
	}
	
	return 0;
}

int GGIgetapi(ggi_visual *vis, int num, char *apiname, char *arguments)
{
	switch(num)
	{
	case 0:
		strcpy(apiname, "display-glide");
		strcpy(arguments, "");
		return 0;
	case 1:
		strcpy(apiname, "generic-stubs");
		strcpy(arguments, "");
		return 0;
	case 2:
		strcpy(apiname, "generic-color");
		strcpy(arguments, "");
		return 0;
	case 3:
		sprintf(apiname, "generic-linear-%d", GT_SIZE(LIBGGI_MODE(vis)->graphtype));
		strcpy(arguments, "");
		return 0;
	}
	
	return -1;
}

		
int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);
	char libname[256], libargs[256];
	int id, err;

	GrScreenResolution_t resolution;
	
	if(GGIcheckmode(vis, mode))
		return -1;
	
	MANSYNC_ignore(vis);

	glidehook->buffer = GR_BUFFER_FRONTBUFFER;
	glidehook->x_start = 0;
	glidehook->y_start = 0;
	glidehook->width = mode->visible.x;
	glidehook->height = mode->visible.y;
	
	/* Fill in ggi_pixelformat */
	memset(LIBGGI_PIXFMT(vis), 0, sizeof(ggi_pixelformat));
	LIBGGI_PIXFMT(vis)->depth=GT_DEPTH(mode->graphtype);
	LIBGGI_PIXFMT(vis)->size=GT_SIZE(mode->graphtype);

	switch(mode->graphtype)	{
	case GT_15BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<5)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<5)-1)<<5;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<5)-1)<<(5+5);

		glidehook->src_format = GR_LFB_SRC_FMT_555;
		glidehook->stride_in_bytes = mode->virt.x * 2;
		break;
		
	case GT_16BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<5)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<6)-1)<<5;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<5)-1)<<(5+6);

		glidehook->src_format = GR_LFB_SRC_FMT_565;
		glidehook->stride_in_bytes = mode->virt.x * 2;
		break;
		
	case GT_24BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<8)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<8)-1)<<8;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<8)-1)<<(8+8);

		glidehook->src_format = GR_LFB_SRC_FMT_8888;
		glidehook->stride_in_bytes = mode->virt.x * 3;
		break;
		
	case GT_32BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<8)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<8)-1)<<8;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<8)-1)<<(8+8);

		glidehook->src_format = GR_LFB_SRC_FMT_8888;
		glidehook->stride_in_bytes = mode->virt.x * 4;
		break;
	default:
		DPRINT("Illegal mode!");
		return GGI_DL_ERROR;
	}
	
	/* FIXME: Allocate the proper size for the bit depth,
	** not always 32
	**
	** HUH??? /Marcus
	*/
	
	if (mode->visible.x == 640 && mode->visible.y == 480)
	{
		
		resolution = GR_RESOLUTION_640x480;
	}
	else if (mode->visible.x == 800 && mode->visible.y == 600)
	{
		
		resolution = GR_RESOLUTION_800x600;
	}
	else if (mode->visible.x == 512 && mode->visible.y == 384)
	{
		
		resolution = GR_RESOLUTION_512x384;
	}
	else 
	{
		DPRINT("Invalid Glide resolution (%dx%d)", mode->visible.x,
		       mode->visible.y);
		return GGI_DL_ERROR;
	}

	
	grSstWinOpen(0, resolution, GR_REFRESH_60Hz,
		     GR_COLORFORMAT_ABGR, GR_ORIGIN_UPPER_LEFT, 2, 1);
	grBufferClear(0xff0000, 0, GR_WDEPTHVALUE_FARTHEST);
	grBufferSwap(1);
	grClipWindow(0,0, (FxU32) mode->visible.x, (FxU32) mode->visible.y);

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));

	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);
	
	_GGIfreedbs(vis);
	
	if((err = do_getmmap(vis)) != 0) 
	{
		return err;
	}

	for (id = 1; GGIgetapi(vis, id, libname, libargs) == 0; id++)
	{
		if (_ggiOpenDL(vis, libname, libargs) == NULL) 
		{
			fprintf(stderr, "display-glide: Error opening the "
				"%s (%s) library\n", libname, libargs);
			return -1;
		}
		DPRINT ("Success in loading %s (%s)\n", libname, libargs);
	}
	
	ggiIndicateChange(vis, GGI_CHG_APILIST);

	MANSYNC_cont(vis);

	return 0;
}

/*
** Check any mode (text/graphics)
*/
int GGIcheckmode(ggi_visual *vis, ggi_mode *tm)
{
	int err = 0;

	LIBGGI_APPASSERT(vis != NULL, "glide: Visual NULL in GGIcheckmode");

	/* FIXME: There are some hardcoded values here; probably it should
	   check memory available, etc., as well as being smarter when
	   resetting GGI_AUTO */
	
	if (tm->frames != 1) {
		tm->frames = 1;
		if (tm->frames != GGI_AUTO) {
			err = -1;
		}
	}

	if (tm->visible.x == GGI_AUTO) tm->visible.x = 512;
	if (tm->visible.y == GGI_AUTO) tm->visible.y = 384;

	if(!(	(tm->visible.x == 512 && tm->visible.y == 384) ||
		(tm->visible.x == 640 && tm->visible.y == 480) ||
		(tm->visible.x == 800 && tm->visible.y == 600))) {
		tm->visible.x = 512;
		tm->visible.y = 384;
		err = -1;
	}

	if (tm->virt.x == GGI_AUTO) {
		tm->virt.x = tm->visible.x;
	}
	if (tm->virt.y == GGI_AUTO) {
		tm->virt.y = tm->visible.y;
	}	

	if (tm->virt.x < tm->visible.x) {
		tm->virt.x = tm->visible.x;
		err = -1;
	}
	if (tm->virt.y < tm->visible.y) {
		tm->virt.y = tm->visible.y;
		err = -1;
	}

        if(     (tm->dpp.x!=1 && tm->dpp.x!=GGI_AUTO) ||
                (tm->dpp.y!=1 && tm->dpp.y!=GGI_AUTO))
                { err = -1; }
        tm->dpp.x = tm->dpp.y = 1;

	if (GT_SCHEME(tm->graphtype) != GT_TRUECOLOR
	    && GT_SCHEME(tm->graphtype) != GT_AUTO) {
		err = -1;
	}
	GT_SETSCHEME(tm->graphtype, GT_TRUECOLOR);
	if (GT_SUBSCHEME(tm->graphtype) != 0
	    && GT_SUBSCHEME(tm->graphtype) != GT_AUTO) {
		err = -1;
	}
	GT_SETSUBSCHEME(tm->graphtype, 0);

	/* FIXME!
	   Could someone please come up with a nice way to handle
	   SIZE/DEPTH properly...
	*/
	switch (GT_DEPTH(tm->graphtype)) {
	case 15:
	case 16:
		if (GT_SIZE(tm->graphtype) != 16
		    && GT_SIZE(tm->graphtype) != GT_AUTO) {
			err = -1;
		}
		GT_SETSIZE(tm->graphtype, 16);
		break;
	case 24:
		if (GT_SIZE(tm->graphtype) != 24
		    && GT_SIZE(tm->graphtype) != 32
		    && GT_SIZE(tm->graphtype) != GT_AUTO) {
			err = -1;
		}
		GT_SETSIZE(tm->graphtype, 32);
		break;
	case GT_AUTO:
		break;
	default:
		GT_SETDEPTH(tm->graphtype, GT_AUTO);
		err = -1;
		break;
	}
	switch (GT_SIZE(tm->graphtype)) {
	case 16:
		if (GT_DEPTH(tm->graphtype) != 15
		    && GT_DEPTH(tm->graphtype) != 16
		    && GT_DEPTH(tm->graphtype) != GT_AUTO) {
			err = -1;
		}
		GT_SETDEPTH(tm->graphtype, 16);
		break;
	case 24:
	case 32:
		if (GT_DEPTH(tm->graphtype) != 24
		    && GT_DEPTH(tm->graphtype) != GT_AUTO) {
			err = -1;
		}
		GT_SETDEPTH(tm->graphtype, 24);
		break;
	case GT_AUTO:
		break;
	default:
		GT_SETSIZE(tm->graphtype, GT_AUTO);
		err = -1;
		break;
	}
	if (GT_DEPTH(tm->graphtype) == GT_AUTO) {
		tm->graphtype = GT_16BIT;
	} else if (GT_SIZE(tm->graphtype) == GT_AUTO) {
		GT_SETSIZE(tm->graphtype, (GT_DEPTH(tm->graphtype)+1)&~8);
	}

        return err;
}

/*
** Get the current mode
*/
int GGIgetmode(ggi_visual *vis, ggi_mode *tm)
{
	LIBGGI_APPASSERT(vis != NULL, "glide: GGIgetmode: Visual == NULL");
	
	/* We assume the mode in the visual to be OK 
	*/
	memcpy(tm, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}

/*************************/
/* set the current flags */
/*************************/
int GGIsetflags(ggi_visual *vis,ggi_flags flags)
{
	LIBGGI_FLAGS(vis)=flags;

	MANSYNC_SETFLAGS(vis,flags);

	return 0;
}
