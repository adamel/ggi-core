/* 
   Graphics library for GGI. Mode management for XF86.

   Copyright (C) 1997,1998 Steve Cheng <steve@ggi-project.org>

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
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include "ggi-dl.h"
#include "internal.h"
#include "Xvisual.h"

int GGIsetorigin(ggi_visual *vis,int x,int y)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	ggi_mode *mode=LIBGGI_MODE(vis);

	if ( x<0 || x> mode->virt.x-mode->visible.x)
		return -EINVAL;

	XF86DGASetViewPort(xhook->display, xhook->screen, x, y);

	return 0;
}

/*
** Finds the appropriate XF86VidMode modeline for x/y.
*/
static int _GGIfindmode(ggi_visual *vis, int visible_x, int visible_y)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	int i;

	/* Find a suitable XF86VidMode and return it */
	for(i = 0; i<xhook->num_modes; i++)
		if(	visible_x == xhook->modes[i]->hdisplay &&
			visible_y == xhook->modes[i]->vdisplay)
			{ return i; }

	/* mode not found */
	return -1;
}

int GGIgetapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
{
	int depth;

	switch(num) {
		case 0: strcpy(apiname  ,"display-dga");
			strcpy(arguments,"");
			return 0;
		case 1: strcpy(apiname ,"generic-stubs");
			strcpy(arguments,"");
			return 0;
		case 2:
			switch(LIBGGI_MODE(vis)->graphtype)
			{
			  case GT_8BIT : depth=8;break;
			  case GT_15BIT: depth=15;break;
			  case GT_16BIT: depth=16;break;
			  case GT_24BIT: depth=24;break;
			  case GT_32BIT: depth=32;break;
			  default: return -1;
			}
			sprintf(apiname, "generic-linear-%d", depth);
			strcpy(arguments,"");
			return 0;
	}
	return -1;
}

static int _GGIdomode(ggi_visual *vis)
{
	int err,id;
	char sugname[256],args[256];

	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);

	_ggiSetupMode(vis);

	for(id=1;0==GGIgetapi(vis,id,sugname,args);id++) {
		err=(_ggiOpenDL(vis,sugname,args)==NULL);
		if (err) {
			fprintf(stderr,"display-dga: Can't open the %s (%s) library.\n",
				sugname,args);
			/* In our special case, fail is always fatal. */
			return err;
		} else {
			DPRINT("Success in loading %s (%s)\n",sugname,args);
		}
	}

	vis->op2d->setorigin=GGIsetorigin;

        /* Override the color operations for X if we are 8 bit palette. */
        if (XLIB_PRIV(vis)->colormap) {
                free(XLIB_PRIV(vis)->colormap);XLIB_PRIV(vis)->colormap=NULL;
        }

        if (LIBGGI_MODE(vis)->graphtype==GT_8BIT) {

                int x;
                XLIB_PRIV(vis)->nocols=256;
                XLIB_PRIV(vis)->colormap=malloc(256*sizeof(ggi_color));
                for(x=0;x<XLIB_PRIV(vis)->nocols;x++)
                {
                        XLIB_PRIV(vis)->colormap[x].r=((x&0xe0)>>5)*0x2492;
                        XLIB_PRIV(vis)->colormap[x].g=((x&0x1c)>>2)*0x2492;
                        XLIB_PRIV(vis)->colormap[x].b=((x&0x03)   )*0x5555;
                }
                vis->opcolor->mapcolor=GGImapcolor;
                vis->opcolor->setpalvec=GGIsetpalvec;
                vis->opcolor->getpalvec=GGIgetpalvec;
                /* This is just to trigger the initial setup. */
                GGIsetpalvec(vis,0,256,XLIB_PRIV(vis)->colormap);
        }
        /* color */
	vis->opcolor->unmappixel=GGIunmappixel;

	return 0;
}

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	struct Xhooks *xhook;

	void *fb;
	int stride, bank_size, mem_size, flags;

	/* First, check if the mode can be set */
	if(GGIcheckmode(vis, tm))
		return -1;

	xhook=LIBGGI_PRIVATE(vis);

	if (LIBGGI_FB_LINEAR(vis)!=NULL) {
		LIBGGI_FB_LINEAR(vis)=NULL;
		LIBGGI_FB_LINEAR_SIZE(vis)=0;
		XF86DGADirectVideo(xhook->display, xhook->screen, 0);
	}

	/* Set XF86VidMode */
	XF86VidModeSwitchToMode(xhook->display, xhook->screen,
		xhook->modes[
			_GGIfindmode(vis, tm->visible.x, tm->visible.y)
		]);

	GET_ROOT;
	XF86DGAGetVideo(xhook->display, xhook->screen, (char**) &fb,
		&stride, &bank_size, &mem_size);
	GIVE_UP_ROOT;

	DPRINT("fb: %p, stride: %d, bank_size: %d, mem_size: %d\n",
		fb, stride, bank_size, mem_size);

	if (bank_size!=mem_size*1024) {
		fprintf(stderr, "Sorry, banked framebuffer layout not supported.\n");
		return GGI_DL_ERROR;
	}
	/* FIXME: Stride is ignored. Need DirectBuffer... */

	LIBGGI_FB_LINEAR(vis) = fb;
	LIBGGI_FB_LINEAR_SIZE(vis) = bank_size;

/* 
 * Not needed. We already have the information.
 *
 * However, for the paranoid, the fields in xhook can be checked 
 * against the information here, and panic if they don't match.
 */
#if 0
	XF86DGAGetViewPortSize(xhook->display, xhook->screen, 
		(int*) &LIBGGI_MODE(vis)->visible.x, (int*) &LIBGGI_MODE(vis)->visible.y);
	DPRINT("viewport: %dx%d\n", LIBGGI_MODE(vis)->visible.x, LIBGGI_MODE(vis)->visible.y);
#endif	
	
	/* Get all the events */
	XGrabKeyboard(xhook->display, DefaultRootWindow(xhook->display), 
		True, GrabModeAsync, GrabModeAsync, CurrentTime);

	XGrabPointer(xhook->display, DefaultRootWindow(xhook->display),
		True, PointerMotionMask | ButtonPressMask | ButtonReleaseMask,
		GrabModeAsync, GrabModeAsync, None, None, CurrentTime);

	if (xhook->cmap)
		XFreeColormap(xhook->display,xhook->cmap);

	if (tm->graphtype==GT_8BIT)
	{
		XVisualInfo vinfo;
		XMatchVisualInfo (xhook->display, xhook->screen, 8, PseudoColor, &vinfo);

		xhook->cmap = XCreateColormap(xhook->display,
				DefaultRootWindow(xhook->display),
				vinfo.visual, AllocAll);

		DPRINT("8-bit visual: X-lib colormap allocated %x.\n",xhook->cmap);
	} else {
		xhook->cmap=0;
	}

	DPRINT("Ready, now taking crash course!\n"); 

	flags = XF86DGADirectGraphics | XF86DGADirectMouse | XF86DGADirectKeyb;
	XF86DGADirectVideo(xhook->display, xhook->screen, flags);

	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));

	return _GGIdomode(vis);
}

/**********************************/
/* check any mode (text/graphics) */
/**********************************/
int GGIcheckmode(ggi_visual *vis,ggi_mode *tm)
{
	struct Xhooks *xhook;
	int depth;
	int err = 0;	/* Flag: if the mode being checked is not found */

	if (vis==NULL) {
		DPRINT("Visual==NULL\n");
		return -1;
	}

	xhook=LIBGGI_PRIVATE(vis);

	if(tm->visible.x==GGI_AUTO) tm->visible.x = xhook->modes[0]->hdisplay;
	if(tm->visible.y==GGI_AUTO) tm->visible.y = xhook->modes[0]->vdisplay;
	if(tm->virt.x==GGI_AUTO) tm->virt.x = xhook->width;
	if(tm->virt.y==GGI_AUTO) tm->virt.y = xhook->height;

	if(	(tm->dpp.x!=1 && tm->dpp.x!=GGI_AUTO) ||
		(tm->dpp.y!=1 && tm->dpp.y!=GGI_AUTO))
		{ err = -1; }
	
	tm->dpp.x = 1;
	tm->dpp.y = 1;

	switch(tm->graphtype)
	{
	  case GT_8BIT : depth=8;break;
	  case GT_15BIT: depth=15;break;
	  case GT_16BIT: depth=16;break;
	  case GT_24BIT: depth=24;break;
	  case GT_32BIT: depth=32;break;
	  default: depth=0;
	}
	if(depth != xhook->depth) {
		if(tm->graphtype != GGI_AUTO)
			err = -1;
		switch(xhook->depth)
		{
		  case 8 : tm->graphtype=GT_8BIT; break;
		  case 15: tm->graphtype=GT_15BIT; break;
		  case 16: tm->graphtype=GT_16BIT; break;
		  case 24: tm->graphtype=GT_24BIT; break;
		  case 32: tm->graphtype=GT_32BIT; break;
		  ggiPanic("Current bitdepth is unsupported by LibGGI!\n");
		}
	}

	/* Virtual resolution is unchangeable */
	if(tm->virt.x != xhook->width || tm->virt.y != xhook->height) {
		tm->virt.x = xhook->width;
		tm->virt.y = xhook->height;
		err = -1;
	}
	
	/* Try to find a suitable XF86 mode. */
	if(_GGIfindmode(vis, tm->visible.x, tm->visible.y)==-1) {
		int sug_x, sug_y, new_x, new_y, i;

		/* If that cannot be done, flag it as an error */
		err = -1;

		/* Then try to find another mode with
		   the next higher resolution */

		sug_x = sug_y = 0x7FFFFFFF;	/* Just the maximum */

		for(i = 0; i<xhook->num_modes; i++) {
			new_x = xhook->modes[i]->hdisplay;
			new_y = xhook->modes[i]->vdisplay;
			if(	new_x >= tm->visible.x &&
				new_y >= tm->visible.y &&
				new_x <= sug_x &&
				new_y <= sug_y)
			{
				sug_x = new_x;
				sug_y = new_y;
			}
		}
		
		/* If the above failed, then use
		   the highest resolution possible */
		if(	sug_x == 0x7FFFFFFF &&
			sug_y == 0x7FFFFFFF)
		{
			sug_x = sug_y = 0;

			for(i = 0; i<xhook->num_modes; i++) {
				new_x = xhook->modes[i]->hdisplay;
				new_y = xhook->modes[i]->vdisplay;
				if(new_x >= sug_x && new_y >= sug_y) {
					sug_x = new_x;
					sug_y = new_y;
				}
			}
		}
		
		tm->visible.x = sug_x;
		tm->visible.y = sug_y;
	}			

	return err;	
}

/************************/
/* get the current mode */
/************************/
int GGIgetmode(ggi_visual *vis,ggi_mode *tm)
{
	DPRINT("In GGIgetmode(%p,%p)\n",vis,tm);
	if (vis==NULL)
		return -1;
	
	if (LIBGGI_MODE(vis)==NULL)
		return -1;

	memcpy(tm,LIBGGI_MODE(vis),sizeof(ggi_mode));

	return 0;
}
