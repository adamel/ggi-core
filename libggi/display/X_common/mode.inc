/* 
   Graphics library for GGI. Mode management.

   Copyright (C) 1998 Marcus Sundberg  [marcus@ggi-project.org]
   Copyright (C) 1997 Jason McMullan   [jmcc@ggi-project.org]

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

/*
 * This file is included by Xlib/mode.c and X/mode.c
 * It contains the following common functions:
 *
 *   static int _GGIgetbpp(ggi_visual *vis);
 *   static ggi_graphtype _GGIautodepth(ggi_visual *vis);
 *   static int _GGIbasiccheck(ggi_visual *vis,ggi_mode *tm,
                               XVisualInfo *vinfo);
 *   static int _GGImaskgetshift(int mask);
 *   int GGIcheckmode(ggi_visual *vis,ggi_mode *tm);
 *   int GGIgetmode(ggi_visual *vis,ggi_mode *tm);
 */  

static int _GGIgetbpp(ggi_visual *vis)
{
	XImage *bppcheckimage;
	unsigned int bits_per_pixel=0;
	
	if ((bppcheckimage=XGetImage(XLIB_PRIV(vis)->display,
				     RootWindow(XLIB_PRIV(vis)->display,
						XLIB_PRIV(vis)->screen),
				     0, 0, 1, 1, AllPlanes, ZPixmap)) != NULL) {
		bits_per_pixel=bppcheckimage->bits_per_pixel;
		XDestroyImage(bppcheckimage);
	}
	return bits_per_pixel;
}

static int _GGIbasiccheck(ggi_visual *vis,ggi_mode *tm, XVisualInfo *vinfo)
{
	int err = 0;
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	unsigned int bits_per_pixel = _GGIgetbpp(vis);
	
	if (tm->graphtype == GT_AUTO) {
		tm->graphtype = ggiBPP2GT(bits_per_pixel);
	}

	switch(tm->graphtype) {
	case GT_8BIT:
		if ((tm->virt.x & ~3) != tm->virt.x) {
			tm->virt.x=((tm->virt.x+3) & ~3);
			err = -1;
			break;
		}
		if (! XMatchVisualInfo(xhook->display, xhook->screen,
				       8, PseudoColor, vinfo)) {
			err = -1;
		}
		break;
	case GT_15BIT:
		if ((tm->virt.x & ~1) != tm->virt.x) {
			tm->virt.x=((tm->virt.x+1) & ~1);
			err = -1;
			break;
		}
		if (! XMatchVisualInfo(xhook->display, xhook->screen,
				       15, TrueColor, vinfo)) {
			err = -1;
		}
		break;
	case GT_16BIT:
		if((tm->virt.x & ~1) != tm->virt.x) {
			tm->virt.x=((tm->virt.x+1) & ~1);
			err = -1;
		}
		if (! XMatchVisualInfo(xhook->display, xhook->screen,
				       16, TrueColor, vinfo)) {
			err = -1;
		}
		break;
	case GT_24BIT:
		if (! XMatchVisualInfo(xhook->display, xhook->screen,
				       24, TrueColor, vinfo)
		    || bits_per_pixel != 24 ) {
			err = -1;
		}
		break;
	case GT_32BIT:
		if (! XMatchVisualInfo(xhook->display, xhook->screen,
				       24, TrueColor, vinfo)
		    || bits_per_pixel != 32 ) {
			err = -1;
		}
		break;
	default:
		err = -1;
	}
	if (err) {
		tm->graphtype = ggiBPP2GT(bits_per_pixel);
	}		
		
	return err;
}

static int _GGImaskgetshift(int mask)
{
	int shift;
	for (shift = 16; mask != 0; mask >>= 1) {
		shift--;
	}
	return shift;
}

/**********************************/
/* check any mode (text/graphics) */
/**********************************/
int GGIcheckmode(ggi_visual *vis,ggi_mode *tm)
{
	XVisualInfo vinfo;      /* Dummy here */
	struct Xhooks *xhook;
	int err = 0;

	if (vis==NULL) {
		DPRINT("Visual==NULL\n");
		return -1;
	}

	xhook=LIBGGI_PRIVATE(vis);

	if(tm->visible.x==GGI_AUTO) 
		tm->visible.x = tm->virt.x==GGI_AUTO? 640 : tm->virt.x;
	if(tm->visible.y==GGI_AUTO)
		tm->visible.y = tm->virt.y==GGI_AUTO? 480 : tm->virt.y;
	if(tm->virt.x==GGI_AUTO) {
		tm->virt.x = (tm->visible.x+3) & ~3;
	}
	if(tm->virt.y==GGI_AUTO)
		tm->virt.y = tm->visible.y;

	if(tm->virt.x < tm->visible.x) {
		tm->virt.x = (tm->visible.x+3) & ~3;
		err = -1;
	}
	if(tm->virt.y < tm->visible.y) {
		tm->virt.y = tm->visible.y;
		err = -1;
	}

	if(	(tm->dpp.x!=1 && tm->dpp.x!=GGI_AUTO) ||
		(tm->dpp.y!=1 && tm->dpp.y!=GGI_AUTO)) {
		err = -1;
	}
	tm->dpp.x = tm->dpp.y = 1;
	
	if (_GGIbasiccheck(vis,tm,&vinfo) != 0) err = -1;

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
	
		/* We assume the mode in the visual to be o.k. */
	memcpy(tm,LIBGGI_MODE(vis),sizeof(ggi_mode));

	return 0;
}

int GGIgetapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
{
	switch(num) {
		case 0:
#ifdef GGI_X_TARGET
			strcpy(apiname  ,"display-x");
#endif
#ifdef GGI_XLIB_TARGET
			strcpy(apiname  ,"display-xlib");
#endif
			strcpy(arguments,"");
			return 0;
		case 1: strcpy(apiname ,"generic-stubs"); 
			strcpy(arguments,"");
			return 0;
#ifdef GGI_X_TARGET
                case 2:
			sprintf(apiname, "generic-linear-%d",  GT_SIZE(LIBGGI_MODE(vis)->graphtype));
                	strcpy(arguments,"");
			return 0;
#endif /* GGI_X_TARGET */
	}

	return -1;
}

static int _GGIdomode(ggi_visual *vis)
{
	int err,id;
	char sugname[256],args[256];
	
	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);

	for(id=1;0==GGIgetapi(vis,id,sugname,args);id++) {
		err=(_ggiOpenDL(vis,sugname,args)==NULL);
		if (err) {
#ifdef GGI_X_TARGET
			fprintf(stderr, "display-x: Can't open the %s (%s) library.\n",				
				sugname,args);
#endif
#ifdef GGI_XLIB_TARGET
			fprintf(stderr,"display-xlib: Can't open the %s (%s) library.\n",
				sugname,args);
#endif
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
		for(x=0;x<XLIB_PRIV(vis)->nocols;x++) {
			XLIB_PRIV(vis)->colormap[x].r=((x&0xe0)>>5)*0x2492;
			XLIB_PRIV(vis)->colormap[x].g=((x&0x1c)>>2)*0x2492;
			XLIB_PRIV(vis)->colormap[x].b=((x&0x03)   )*0x5555;
		} 
		vis->opcolor->setpalvec=GGIsetpalvec;
		vis->opcolor->getpalvec=GGIgetpalvec;
		/* This is just to trigger the initial setup. */
		GGIsetpalvec(vis,0,256,XLIB_PRIV(vis)->colormap);
	}
	/* color */
	vis->opcolor->mapcolor=GGImapcolor;
	vis->opcolor->unmappixel=GGIunmappixel;

#ifdef GGI_X_TARGET
	/* X can pan on a larger bitmap ;-) */
	vis->opdraw->setorigin=GGIsetorigin;
#endif
#ifdef GGI_XLIB_TARGET
	vis->opgc->gcchanged=GGIgcchanged;
	 
		/* pixels */
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->_drawpixel=GGIdrawpixel;
	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->getpixel=GGIgetpixel;

		/* lines */
	vis->opdraw->drawline=GGIdrawline;
	vis->opdraw->_drawhline=GGIdrawhline;
	vis->opdraw->puthline=GGIputhline;
	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->_drawvline=GGIdrawvline;
	vis->opdraw->putvline=GGIputvline;
	 
		/* boxes */
	vis->opdraw->drawbox=GGIdrawbox;
	vis->opdraw->putbox=GGIputbox;
	vis->opdraw->copybox=GGIcopybox;
	vis->opdraw->getbox=GGIgetbox;
	vis->opdraw->fillscreen=GGIfillscreen;
		/* text */
/*	Not operational yet. */
/*	vis->opdraw->putc=GGIputc; */
#endif /* GGI_XLIB_TARGET */
        
	return 0;
}

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{
	struct Xhooks *xhook=LIBGGI_PRIVATE(vis);
	XSizeHints hint;
	unsigned int fg, bg;
	XVisualInfo vinfo;
	int rc;
	void *fbaddr;
	int i;
	
	if ((rc=GGIcheckmode(vis,tm))) return rc;

	if (xhook->XLibLock++!=0) 
		{xhook->XLibLock--;return -EAGAIN;}	/* FIXME use spinlocks here !*/
	
#ifdef GGI_X_TARGET
	if (!MANSYNC_ISASYNC(vis))
		_mansync_ignore(vis);
#endif /* GGI_X_TARGET */

	_GGIbasiccheck(vis,tm,&vinfo);
	
	/* Fill in ggi_pixelformat and shifts */
	memset(LIBGGI_PIXFMT(vis), 0, sizeof(ggi_pixelformat));
	xhook->red_shift=_GGImaskgetshift(LIBGGI_PIXFMT(vis)->red_mask=vinfo.red_mask);
	xhook->green_shift=_GGImaskgetshift(LIBGGI_PIXFMT(vis)->green_mask=vinfo.green_mask);
	xhook->blue_shift=_GGImaskgetshift(LIBGGI_PIXFMT(vis)->blue_mask=vinfo.blue_mask);
	LIBGGI_PIXFMT(vis)->depth=GT_DEPTH(tm->graphtype);
	LIBGGI_PIXFMT(vis)->size=GT_SIZE(tm->graphtype);
	LIBGGI_PIXFMT(vis)->clut_mask = 0;
	if (GT_SCHEME(tm->graphtype) == GT_PALETTE) {
		for (i=0; i < GT_DEPTH(tm->graphtype); i++)
			LIBGGI_PIXFMT(vis)->clut_mask
				= (LIBGGI_PIXFMT(vis)->clut_mask << 1) | 1;
	}
	
	DPRINT("Red,   shift: %ld, mask: 0x%x\n", xhook->red_shift, LIBGGI_PIXFMT(vis)->red_mask);
	DPRINT("Green, shift: %ld, mask: 0x%x\n", xhook->green_shift, LIBGGI_PIXFMT(vis)->green_mask);
	DPRINT("Blue,  shift: %ld, mask: 0x%x\n", xhook->blue_shift, LIBGGI_PIXFMT(vis)->blue_mask);
	
#ifdef GGI_X_TARGET
	xhook->xoff=xhook->yoff=0;
	xhook->ysplit=tm->visible.y;
#endif /* GGI_X_TARGET */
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

#ifdef GGI_X_TARGET
	if (xhook->ximage)
		XDestroyImage(xhook->ximage);

	for (i=LIBGGI_DBLIST(vis)->app.num-1; i >= 0; i--) {
#ifndef NO_SHM
		if (xhook->shminfo.shmid!=-1) {	
			XShmDetach(xhook->display, &(xhook->shminfo));
			DPRINT("Detach\n");
			if (LIBGGI_DBLIST(vis)->app.bufs[i]->write!=NULL) {
				shmdt(LIBGGI_DBLIST(vis)->app.bufs[i]->write);
			}
		}
#endif
		_ggi_db_del_buffer(&LIBGGI_DBLIST(vis)->app,i);
	}
#endif /* GGI_X_TARGET */

	xhook->window = XCreateSimpleWindow (xhook->display,
				 RootWindow (xhook->display,xhook->screen),
				 hint.x, hint.y,
				 hint.width, hint.height,
				 2, fg, bg);
  
	DPRINT("X-lib has window.\n");

	/* Tell other applications about this window */
	XSetStandardProperties (xhook->display, xhook->window, "GGI-on-X", "GGI-on-X", None, NULL, 0, &hint);

	if (!xhook->gc)
	  	xhook->gc = XCreateGC(xhook->display, xhook->window, 0, 0);
#ifdef GGI_XLIB_TARGET
	if (!xhook->tempgc)
		xhook->tempgc = XCreateGC(xhook->display, xhook->window, 0, 0);
	DPRINT("X-lib GCs allocated.\n");
#endif
#ifdef GGI_X_TARGET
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

		fbaddr = xhook->shminfo.shmaddr
			= xhook->ximage->data =
			(char *) shmat(xhook->shminfo.shmid,0,0);
		xhook->shminfo.readOnly=False;
	
		DPRINT("X: shmat success at %p.\n", fbaddr);

		/* Check if XShm is available */
		shmerror = 0;
		oldshmerrorhandler = XSetErrorHandler(shmerrorhandler);
		XShmAttach(xhook->display, &(xhook->shminfo));

		XSync(xhook->display,0);
		XSetErrorHandler(oldshmerrorhandler);

		if (shmerror) {
			if (fbaddr!=NULL) {
				shmdt(fbaddr);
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
#endif /* ! NO_SHM */
	{
		fbaddr = (char *) malloc(tm->virt.x*tm->virt.y*vinfo.depth);
		DPRINT("X: Buffer allocated %p.\n", fbaddr);

		xhook->ximage = XCreateImage(
			xhook->display, vinfo.visual, vinfo.depth,
			ZPixmap, /* format */
			0, 	 /* offset */
			fbaddr,	/* data */
			tm->virt.x,tm->virt.y, /* size */
			8,	/* bitmap_pad*/
			0 
			);

		DPRINT("X: Image allocated.\n");
	}

	/* Set up directbuffer */
	_ggi_db_add_buffer(&LIBGGI_DBLIST(vis)->app, _ggi_db_get_new());
	LIBGGI_APPBUFS(vis)[0]->frame = 0;
	LIBGGI_APPBUFS(vis)[0]->type = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_APPBUFS(vis)[0]->read = LIBGGI_APPBUFS(vis)[0]->write = fbaddr;
	LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride
		= xhook->ximage->bytes_per_line;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);
#endif /* GGI_X_TARGET */

	XResizeWindow(xhook->display, xhook->window, tm->visible.x, tm->visible.y);
	DPRINT("X: Resize.\n");

	DPRINT("X: About to map.\n");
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

#ifdef GGI_XLIB_TARGET
	/* Turn on backing store */
	{
		XSetWindowAttributes attrib;
		attrib.backing_store=Always;
		XChangeWindowAttributes(xhook->display, xhook->window,
								CWBackingStore, &attrib);
	}
#endif /* GGI_XLIB_TARGET */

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

	GGIflush(vis);
	
	DPRINT("X: Flush.\n");
	
	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));

	xhook->XLibLock--;	/* FIXME Spinlocks ... */

#ifdef GGI_X_TARGET
	if (!(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
#ifdef MANSYNC_CHILD
		if (_GGI_mansync_hook->nrsync)
			_mansync_cont(vis);
		else {
			_GGI_mansync_hook->nrsync++;
			_mansync_start(vis);
		}
#else
		_mansync_start(vis);
#endif
	}
#endif /* GGI_X_TARGET */

	return _GGIdomode(vis);
}
