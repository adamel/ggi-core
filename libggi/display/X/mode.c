/* 
   Graphics library for GGI. Mode management.

   Copyright (C) 1997 Jason McMullan - jmcc@cs.cmu.edu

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
#include <string.h>

#include "ggi-dl.h"
#include "Xvisual.h"
#include "../common/X-mode.inc"

int GGIsetorigin(ggi_visual *vis,int x,int y)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	ggi_mode *mode=LIBGGI_MODE(vis);

	if ( x<0 || x> mode->virt.x-mode->visible.x ||
	     y<0 || y> mode->virt.y-xhook->ysplit )
	     return -EINVAL;

	xhook->xoff=x;
	xhook->yoff=y;
	ggiFlush(vis);
	
	return 0;
}

int GGIgetapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
{
	int depth;

	switch(num) {
		case 0: strcpy(apiname  ,"display-x");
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
	
	GGIgetapi(vis, 2, sugname, args);

	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);

	_ggiSetupMode(vis);

	for(id=1;0==GGIgetapi(vis,id,sugname,args);id++) {
		err=(_ggiOpenDL(vis,sugname,args)==NULL);
		if (err) {
			fprintf(stderr,"display-memory: Can't open the %s (%s) library.\n",
				sugname,args);
			/* In our special case, fail is always fatal. */
			return err;
		} else {
			DPRINT("Success in loading %s (%s)\n",sugname,args);
		}
	}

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

	/* X can pan on a larger bitmap ;-) */
	vis->op2d->setorigin=GGIsetorigin;
        
	return 0;
}

static int _GGIdoflush(struct Xhooks *xhook)
{
	
	if (xhook->XLibLock++!=0) 
		{xhook->XLibLock--;return -EAGAIN;}	/* FIXME use spinlocks here !*/

	if (xhook->cmap && xhook->cmap_first<xhook->cmap_last) {

		int x;
		XColor xcol;
	       	for(x=xhook->cmap_first;x<xhook->cmap_last;x++)
       		{
       			xcol.red  =xhook->colormap[x].r;
	       		xcol.green=xhook->colormap[x].g;
       			xcol.blue =xhook->colormap[x].b;
       			xcol.pixel=x;
	       		xcol.flags= DoRed | DoGreen | DoBlue ;
       			XStoreColor(xhook->display, xhook->cmap,&xcol);
	       	}
		xhook->cmap_first=256;
		xhook->cmap_last=0;
		XSetWindowColormap(xhook->display, xhook->window, xhook->cmap);
	}

#ifndef NO_SHM
	if (xhook->have_shm)
	{
		XShmPutImage(xhook->display, xhook->window, xhook->gc,
			  xhook->ximage, 
			  xhook->xoff, xhook->yoff, /* panning ! */
			  0, 0,
			  xhook->viswidth,
			  xhook->ysplit, 0);

		if (xhook->ysplit<xhook->visheight)
			XShmPutImage(xhook->display, xhook->window, xhook->gc,
				  xhook->ximage, 
				  0, 0,
				  0, xhook->ysplit,
				  xhook->viswidth,
				  xhook->visheight-xhook->ysplit, 0);
	} else 
#endif
		{

		XPutImage(xhook->display, xhook->window, xhook->gc,
			  xhook->ximage, 
			  xhook->xoff, xhook->yoff, /* panning ! */
			  0, 0,
			  xhook->viswidth, 
			  xhook->ysplit);

		if (xhook->ysplit<xhook->visheight)
			XPutImage(xhook->display, xhook->window, xhook->gc,
				  xhook->ximage, 
				  0, 0,
				  0, xhook->ysplit, /* panning ! */
				  xhook->viswidth, 
				  xhook->visheight-xhook->ysplit);
	}

	XSync(xhook->display,0);
	xhook->XLibLock--;	/* FIXME Spinlocks ... */

	return 0;
}

#include "../common/mansync.inc"

#ifdef MANSYNC_CHILD
int GGIflush(ggi_visual *vis)
{
	if (!XLIB_PRIV(vis)->ximage) return -1;
	
	if (MANSYNC_ISASYNC && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		if (!mansync_hook_with_a_clashpreventing_name.nrsync)
			_mansync_start(vis);
		else
			MANSYNC_ISASYNC = 0;
		mansync_hook_with_a_clashpreventing_name.nrsync++;
	} else if (!MANSYNC_ISASYNC && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		mansync_hook_with_a_clashpreventing_name.nrsync--;
		if (!mansync_hook_with_a_clashpreventing_name.nrsync)
			_mansync_stop(vis);
		else
			MANSYNC_ISASYNC = 1;
	}
	
	return _GGIdoflush(XLIB_PRIV(vis));
}
#else
int GGIflush(ggi_visual *vis)
{
	if (MANSYNC_ISASYNC && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))
	   _mansync_start(vis);

	else if (!MANSYNC_ISASYNC && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC))
	     _mansync_stop(vis);

	return MANSYNC_ISASYNC;
}
#endif /* MANSYNC_CHILD */

#ifndef NO_SHM
/* Hack to fall back when shm is not working. */
static int	shmerror;
static int	(*oldshmerrorhandler) (Display *, XErrorEvent *);

static int shmerrorhandler (Display * disp, XErrorEvent * event)
{
	if (event->error_code == BadAccess)
		shmerror=1;
	else
		(*oldshmerrorhandler) (disp, event);
	return 0;
}
#endif

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	struct Xhooks *xhook;
	XSizeHints hint;
	unsigned int fg, bg;
	XVisualInfo vinfo;
	int rc;
	
	if ((rc=GGIcheckmode(vis,tm))) return rc;

	xhook=LIBGGI_PRIVATE(vis);

	if (XLIB_PRIV(vis)->XLibLock++!=0) 
		{XLIB_PRIV(vis)->XLibLock--;return -EAGAIN;}	/* FIXME use spinlocks here !*/
	if (!(xhook->isasync))
		_mansync_ignore(vis);
	
	_GGIbasiccheck(vis,tm,&vinfo);
	
	xhook->xoff=xhook->yoff=0;
	xhook->ysplit=tm->visible.y;
	xhook->viswidth=tm->visible.x;
	xhook->visheight=tm->visible.y;

	/* Fill in hint structure. Minimal window until we know better. */
	hint.x      = hint.y      = 0;
	hint.width  = tm->visible.x;
	hint.height = tm->visible.y;
	hint.flags  = PSize | PMinSize | PMaxSize;
	hint.min_width = tm->visible.x;
	hint.min_height = tm->visible.y;
	hint.max_width = tm->visible.x;
	hint.max_height = tm->visible.y;
  
	/* Get some colors */
	bg = WhitePixel (xhook->display, xhook->screen);
	fg = BlackPixel (xhook->display, xhook->screen);
	DPRINT("X-lib has colors.\n");
  
	if (xhook->window) 
		XDestroyWindow(xhook->display,xhook->window);

	if (xhook->ximage)
		XDestroyImage(xhook->ximage);

#ifndef NO_SHM
	if (xhook->shminfo.shmid!=-1) {	
		XShmDetach(xhook->display, &(xhook->shminfo));
		DPRINT("Detach\n");
		if (LIBGGI_FB_LINEAR(vis)!=NULL) {
			shmdt(LIBGGI_FB_LINEAR(vis));
		}
	}
#endif
	if (LIBGGI_FB_LINEAR(vis)!=NULL) {
		LIBGGI_FB_LINEAR(vis)=NULL;
		LIBGGI_FB_LINEAR_SIZE(vis)=0;
	}


	xhook->window = XCreateSimpleWindow (xhook->display,
				 RootWindow (xhook->display,xhook->screen),
				 hint.x, hint.y,
				 hint.width, hint.height,
				 2, fg, bg);
  
	DPRINT("X-lib has window.\n");

	XSelectInput(xhook->display, xhook->window,
	             KeyPressMask|KeyReleaseMask|
	             ButtonPressMask|ButtonReleaseMask|
	             PointerMotionMask);

	/* Tell other applications about this window */
	XSetStandardProperties (xhook->display, xhook->window, "GGI-on-X", "GGI-on-X", None, NULL, 0, &hint);

	if (!xhook->gc)
	  	xhook->gc = XCreateGC(xhook->display, xhook->window, 0, 0);
	DPRINT("X-lib GC allocated.\n");

#ifndef NO_SHM
	if (xhook->have_shm)
	{
		DPRINT("X: mode setting\n");
		xhook->ximage = XShmCreateImage(
			xhook->display, vinfo.visual, vinfo.depth,
			ZPixmap, 
			0, 
			&(xhook->shminfo),
			tm->virt.x,tm->virt.y);

#ifdef LITTLE_ENDIAN_ARCHITECTURE
		xhook->ximage->byte_order = LSBFirst;
		xhook->ximage->bitmap_bit_order = LSBFirst;
#else
		xhook->ximage->byte_order = MSBFirst;
		xhook->ximage->bitmap_bit_order = MSBFirst;
#endif

		xhook->shminfo.shmid = 
			shmget(IPC_PRIVATE, (unsigned int) 
				tm->virt.x*tm->virt.y*vinfo.depth,
				IPC_CREAT | 0777);

		LIBGGI_FB_LINEAR(vis)=xhook->shminfo.shmaddr=xhook->ximage->data = 
			(char *) shmat(xhook->shminfo.shmid,0,0);
		xhook->shminfo.readOnly=False;
	
		DPRINT("X: shmat success at %p.\n",LIBGGI_FB_LINEAR(vis));

		/* Argh ... X sometimes says it can XShm but it can't ... */
		shmerror = 0;
		oldshmerrorhandler = XSetErrorHandler(shmerrorhandler);
		XShmAttach(xhook->display, &(xhook->shminfo));

		XSync(xhook->display,0);
		XSetErrorHandler(oldshmerrorhandler);

		if (shmerror) {
			if (LIBGGI_FB_LINEAR(vis)!=NULL) {
				shmdt(LIBGGI_FB_LINEAR(vis));
				LIBGGI_FB_LINEAR(vis)=NULL;
			}
			if (xhook->ximage) {
				XDestroyImage(xhook->ximage);
				xhook->ximage=NULL;
			}
			xhook->shminfo.shmid = -1;
			xhook->have_shm = 0;
			DPRINT("X: XShmAttach failed - trying without shm.\n");
		} else {
			shmctl(xhook->shminfo.shmid, IPC_RMID, 0);
			DPRINT("X: ShmAllDone.\n");
		}
	}

	if (! xhook->have_shm)
#endif
	{
		LIBGGI_FB_LINEAR(vis)= 
			(char *) malloc(tm->virt.x*tm->virt.y*vinfo.depth);
		DPRINT("X: Buffer allocated %p.\n",LIBGGI_FB_LINEAR(vis));

		xhook->ximage = XCreateImage(
			xhook->display, vinfo.visual, vinfo.depth,
			ZPixmap, /* format */
			0, 	 /* offset */
			LIBGGI_FB_LINEAR(vis),	/* data */
			tm->virt.x,tm->virt.y, /* size */
			8,	/* bitmap_pad*/
			0 
			);

		DPRINT("X: Image allocated.\n");
	}

	XResizeWindow(xhook->display, xhook->window, tm->visible.x, tm->visible.y);
	DPRINT("X: Resize.\n");

	DPRINT("About to map.\n");
	/* Map window. */
	XSelectInput (xhook->display, xhook->window, ExposureMask);
	XMapRaised(xhook->display, xhook->window);
	XFlush(xhook->display);
		/* Wait for window to become mapped */
	{
		XEvent        event;
		XNextEvent (xhook->display, &event);
	}
	DPRINT("X: Window Mapped.\n");

		/* Select input events to listen for */
	XSelectInput(xhook->display, xhook->window, 
				 KeyPressMask|KeyReleaseMask|
				 ButtonPressMask|ButtonReleaseMask|
				 PointerMotionMask);

	if (xhook->cmap)
		XFreeColormap(xhook->display,xhook->cmap);

	if (tm->graphtype==GT_8BIT) {
		xhook->cmap = XCreateColormap(xhook->display, xhook->window, 
									  vinfo.visual, 
									  AllocAll);
		 
		xhook->cmap_first=256;
		xhook->cmap_last=0;
		 
		DPRINT("X-lib colormap allocated %x.\n",xhook->cmap);
	} else {
		xhook->cmap = XCreateColormap(xhook->display, xhook->window, 
									  vinfo.visual, 
									  AllocNone);
	}

	_GGIdoflush(xhook);
	
	DPRINT("X: Flush.\n");
	
	if (!(xhook->isasync))
		_mansync_cont(vis);

	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));

	xhook->XLibLock--;	/* FIXME Spinlocks ... */

	return _GGIdomode(vis);
}
