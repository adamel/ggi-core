/* $Id$
***************************************************************************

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

***************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <ggi/internal/ggi-dl.h>
#include "glidevisual.h"
#include "../../default/color/color.h"

#define DOSHIFT(val, shift)  \
	(((shift) >= 0) ? (val) << (shift) : (val) >> -(shift))
void
GGIgcchanged(ggi_visual *vis, int mask)
{
	if ((mask & GGI_GCCHANGED_CLIP)) {
		int 
			tlx = LIBGGI_GC(vis)->cliptl.x,
			tly = LIBGGI_GC(vis)->cliptl.y,
			brx = LIBGGI_GC(vis)->clipbr.x,
			bry = LIBGGI_GC(vis)->clipbr.y;
		if (tlx > 0) tlx--;
		if (tly > 0) tly--;
		if (brx < LIBGGI_VIRTX(vis)) brx--;
		if (bry < LIBGGI_VIRTY(vis)) bry--;

		grClipWindow(tlx, tly, brx, bry);
	}
	if ((mask & GGI_GCCHANGED_FG)) {
		color_hook *ck = (color_hook *) vis->colorpriv;
		GLIDE_PRIV(vis)->fgvertex.r
			= DOSHIFT(LIBGGI_GC(vis)->fg_color
				  & LIBGGI_PIXFMT(vis)->red_mask,
				  8 - ck->red_total);
		GLIDE_PRIV(vis)->fgvertex.g
			= DOSHIFT(LIBGGI_GC(vis)->fg_color
				  & LIBGGI_PIXFMT(vis)->green_mask,
				  8 - ck->green_total);
		GLIDE_PRIV(vis)->fgvertex.b =
			DOSHIFT(LIBGGI_GC(vis)->fg_color
				& LIBGGI_PIXFMT(vis)->blue_mask,
				8 - ck->blue_total);
		GLIDE_PRIV(vis)->fgvertex.a = 255;
	}
	if ((mask & GGI_GCCHANGED_BG)) {
		color_hook *ck = (color_hook *) vis->colorpriv;
		GLIDE_PRIV(vis)->bgvertex.r
			= DOSHIFT(LIBGGI_GC(vis)->bg_color
				  & LIBGGI_PIXFMT(vis)->red_mask,
				  8 - ck->red_total);
		GLIDE_PRIV(vis)->bgvertex.g
			= DOSHIFT(LIBGGI_GC(vis)->bg_color
				  & LIBGGI_PIXFMT(vis)->green_mask,
				  8 - ck->green_total);
		GLIDE_PRIV(vis)->bgvertex.b =
			DOSHIFT(LIBGGI_GC(vis)->bg_color
				& LIBGGI_PIXFMT(vis)->blue_mask,
				8 - ck->blue_total);
		GLIDE_PRIV(vis)->bgvertex.a = 255;
	}
}

int GGIflush(ggi_visual *vis)
{
#if 0 /* Don't use DirectBuffer */
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);

	grLfbWriteRegion(glidehook->buffer, glidehook->x_start, 
			 glidehook->y_start, glidehook->src_format,
			 glidehook->width, glidehook->height, 
			 glidehook->stride_in_bytes, glidehook->data);
#endif
	grSstIdle();
	
	return 0;
}

#if 0 /* Don't use DirectBuffer */
static int do_dbstuff(ggi_visual *vis)
{
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);
	int size = LIBGGI_FB_SIZE(LIBGGI_MODE(vis));
	
	glidehook->data = _ggi_malloc(size);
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

	   
	return 0;
}
#endif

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
#if 0 /* Don't use DirectBuffer */
	case 3:
		sprintf(apiname, "generic-linear-%d", GT_SIZE(LIBGGI_MODE(vis)->graphtype));
		strcpy(arguments, "");
		return 0;
#endif
	}
	
	return -1;
}

		
int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{
	struct glide_hooks *glidehook = LIBGGI_PRIVATE(vis);
	char libname[256], libargs[256];
	int id;

	GrScreenResolution_t resolution;
	
	if(GGIcheckmode(vis, mode))
		return -1;
	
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
		glidehook->bytes_per_pixel = 2;
		break;
		
	case GT_16BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<5)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<6)-1)<<5;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<5)-1)<<(5+6);

		glidehook->src_format = GR_LFB_SRC_FMT_565;
		glidehook->bytes_per_pixel = 2;
		break;
		
	case GT_24BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<8)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<8)-1)<<8;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<8)-1)<<(8+8);

		glidehook->src_format = GR_LFB_SRC_FMT_8888;
		glidehook->bytes_per_pixel = 3;
		break;
		
	case GT_32BIT:
		LIBGGI_PIXFMT(vis)->blue_mask  = ((1<<8)-1);
		LIBGGI_PIXFMT(vis)->green_mask = ((1<<8)-1)<<8;
		LIBGGI_PIXFMT(vis)->red_mask   = ((1<<8)-1)<<(8+8);

		glidehook->src_format = GR_LFB_SRC_FMT_8888;
		glidehook->bytes_per_pixel = 4;
		break;
	default:
		LIBGGI_ASSERT(0, "Glide: Illegal mode!");
		return -1;
	}
	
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
		LIBGGI_ASSERT(0, "Invalid Glide resolution!");
		return -1;
	}

	if (glidehook->setmodesuccess) {
		mouse_exit(vis);
		keyboard_exit(vis);
		vtswitch_close(vis);
		grSstWinClose();
	}
	
	grSstWinOpen(0, resolution, GR_REFRESH_70Hz,
		     GR_COLORFORMAT_ABGR, GR_ORIGIN_UPPER_LEFT, 2, 0);
	vis->d_frame_num = 0;
	vis->r_frame_num = 0;
	vis->w_frame_num = 0;
	glidehook->readbuf = GR_BUFFER_FRONTBUFFER;
	glidehook->writebuf = GR_BUFFER_FRONTBUFFER;
	grRenderBuffer(GR_BUFFER_FRONTBUFFER);
	
	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));

	_ggiZapMode(vis, ~GGI_DL_OPDISPLAY);
	
#if 0 /* Don't use DirectBuffer */
	_GGIfreedbs(vis);
	
	if((err = do_dbstuff(vis)) != 0) 
	{
		return err;
	}
#endif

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
	
	/* Drawing functions */
		/* framebuffer */
	vis->opdraw->setreadframe=GGIsetreadframe;
	vis->opdraw->setwriteframe=GGIsetwriteframe;
	vis->opdraw->setdisplayframe=GGIsetdisplayframe;
		/* misc */
	vis->opdraw->fillscreen=GGIfillscreen;
		/* pixels */
	vis->opdraw->drawpixel_nc = GGIdrawpixel;
	vis->opdraw->drawpixel    = GGIdrawpixel;
	vis->opdraw->putpixel_nc  = GGIputpixel;
	vis->opdraw->putpixel     = GGIputpixel;
	vis->opdraw->getpixel     = GGIgetpixel;
		/* lines */
	vis->opdraw->drawline     = GGIdrawline;
	vis->opdraw->drawhline_nc = GGIdrawhline;
	vis->opdraw->drawhline    = GGIdrawhline;
	vis->opdraw->drawvline_nc = GGIdrawvline;
	vis->opdraw->drawvline    = GGIdrawvline;
	vis->opdraw->puthline     = GGIputhline;
	vis->opdraw->putvline     = GGIputvline;
	vis->opdraw->gethline     = GGIgethline;
	vis->opdraw->getvline     = GGIgetvline;
		/* boxes */
	vis->opdraw->drawbox=GGIdrawbox;
/*	vis->opdraw->copybox=GGIcopybox;*/
	vis->opdraw->putbox=GGIputbox;
	vis->opdraw->getbox=GGIgetbox;

	/* GC management */
	vis->opgc->gcchanged = GGIgcchanged;
	
	ggiIndicateChange(vis, GGI_CHG_APILIST);

	if (vtswitch_open(vis) < 0) {
		return -1;
	}

	keyboard_init(vis);
	mouse_init(vis, GLIDE_PRIV(vis)->mousetype);

	glidehook->setmodesuccess = 1;

	return 0;
}

int GGIcheckmode(ggi_visual *vis, ggi_mode *tm)
{
	int err = 0;

	LIBGGI_APPASSERT(vis != NULL, "glide: Visual NULL in GGIcheckmode");
	
	if (tm->frames == GGI_AUTO) {
		tm->frames = 1;
	}
	if (tm->frames < 1) {
		err = -1;
		tm->frames = 1;
	}
	if (tm->frames > 2) {
		err = -1;
		tm->frames = 2;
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

void handle_switched_away(ggi_visual *vis)
{
	grSstControl(GR_CONTROL_DEACTIVATE);
}


void handle_switched_back(ggi_visual *vis)
{
	grSstControl(GR_CONTROL_ACTIVATE);
}
