/* $Id$
******************************************************************************

   Mode management for display-X and display-Xlib.

   Copyright (C) 1998 Marcus Sundberg   [marcus@ggi-project.org]
   Copyright (C) 1998 Steve Cheng       [steve@ggi-project.org]
   Copyright (C) 1998 Andreas Beck      [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan    [jmcc@ggi-project.org]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

/*
 * This file is included by Xlib/mode.c and X/mode.c
 * It contains the following common functions:
 *
 *   static int _GGIgetbpp(ggi_visual *vis);
 *   static ggi_graphtype _GGIautodepth(ggi_visual *vis);
 *   static int _GGIbasiccheck(ggi_visual *vis,ggi_mode *tm,
                               XVisualInfo *vinfo);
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
	struct Xhooks *priv=LIBGGI_PRIVATE(vis);
	unsigned int bits_per_pixel = _GGIgetbpp(vis);
	ggi_graphtype good_gt;
	
	good_gt = GT_CONSTRUCT((bits_per_pixel > 24) ? 24 : bits_per_pixel,
	      (bits_per_pixel <= 8) ? GT_PALETTE : GT_TRUECOLOR, 
	      bits_per_pixel);

	if (tm->graphtype == GT_AUTO) {
		tm->graphtype = good_gt;
	}

	switch(tm->graphtype) {
	case GT_8BIT:
		if ((tm->virt.x & ~3) != tm->virt.x) {
			tm->virt.x=((tm->virt.x+3) & ~3);
			err = -1;
			break;
		}
		if (! XMatchVisualInfo(priv->display, priv->screen,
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
		if (! XMatchVisualInfo(priv->display, priv->screen,
				       15, TrueColor, vinfo)) {
			err = -1;
		}
		break;
	case GT_16BIT:
		if((tm->virt.x & ~1) != tm->virt.x) {
			tm->virt.x=((tm->virt.x+1) & ~1);
			err = -1;
		}
		if (! XMatchVisualInfo(priv->display, priv->screen,
				       16, TrueColor, vinfo)) {
			err = -1;
		}
		break;
	case GT_24BIT:
		if (! XMatchVisualInfo(priv->display, priv->screen,
				       24, TrueColor, vinfo)
		    || bits_per_pixel != 24 ) {
			err = -1;
		}
		break;
	case GT_32BIT:
		if (! XMatchVisualInfo(priv->display, priv->screen,
				       24, TrueColor, vinfo)
		    || bits_per_pixel != 32 ) {
			err = -1;
		}
		break;
	default:
		err = -1;
	}
	if (err) {
		tm->graphtype = good_gt;
	}		
		
	return err;
}

/**********************************/
/* check any mode (text/graphics) */
/**********************************/
int GGI_X_checkmode(ggi_visual *vis,ggi_mode *tm)
{
	XVisualInfo vinfo;      /* Dummy here */
	struct Xhooks *priv;
	int err = 0;

	LIBGGI_APPASSERT(vis != NULL, "GGIcheckmode: Visual == NULL");

	priv=LIBGGI_PRIVATE(vis);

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

	if(tm->frames==GGI_AUTO)
		tm->frames = 1;

#ifdef GGI_X_TARGET
	if(tm->frames>8) {
		tm->frames = 8;
#endif
#ifdef GGI_XLIB_TARGET
	if(tm->frames>1) {
		tm->frames = 1;
#endif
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
int GGI_X_getmode(ggi_visual *vis,ggi_mode *tm)
{
	LIBGGI_APPASSERT(vis != NULL, "GGIgetmode: Visual == NULL");

	/* We assume the mode in the visual to be o.k. */
	memcpy(tm,LIBGGI_MODE(vis),sizeof(ggi_mode));

	return 0;
}

int GGI_X_getapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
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
		case 2: strcpy(apiname ,"generic-color"); 
			strcpy(arguments,"");
			return 0;
#ifdef GGI_X_TARGET
                case 3:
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

	for(id=1;0==GGI_X_getapi(vis,id,sugname,args);id++) {
		err=(_ggiOpenDL(vis,sugname,args,NULL)==NULL);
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
			DPRINT_LIBS("X: GGIsetmode: success in loading %s (%s)\n",sugname,args);
		}
	}

	/* color */
	/*vis->opcolor->mapcolor=GGImapcolor;*/
	/*vis->opcolor->unmappixel=GGIunmappixel;*/
	if(GT_SCHEME(LIBGGI_GT(vis))==GT_PALETTE)
		vis->opcolor->setpalvec=GGI_X_setpalvec;

#ifdef GGI_X_TARGET
	/* X can pan on a larger bitmap ;-) */
	vis->opdraw->setorigin=GGI_X_setorigin;

	/* X can also page flip ;-) */
	vis->opdraw->setdisplayframe=GGI_X_setdisplayframe;
#endif
#ifdef GGI_XLIB_TARGET
	vis->opgc->gcchanged=GGI_Xlib_gcchanged;
	 
		/* pixels */
	vis->opdraw->drawpixel_nc=GGI_Xlib_drawpixel;
	vis->opdraw->drawpixel=GGI_Xlib_drawpixel;
	vis->opdraw->putpixel_nc=GGI_Xlib_putpixel;
	vis->opdraw->putpixel=GGI_Xlib_putpixel;
	vis->opdraw->getpixel=GGI_Xlib_getpixel;

		/* lines */
	vis->opdraw->drawline=GGI_Xlib_drawline;
	vis->opdraw->drawhline_nc=GGI_Xlib_drawhline;
	vis->opdraw->drawhline=GGI_Xlib_drawhline;
	vis->opdraw->puthline=GGI_Xlib_puthline;
	vis->opdraw->drawvline_nc=GGI_Xlib_drawvline;
	vis->opdraw->drawvline=GGI_Xlib_drawvline;
	vis->opdraw->putvline=GGI_Xlib_putvline;
	 
		/* boxes */
	vis->opdraw->drawbox=GGI_Xlib_drawbox;
	vis->opdraw->putbox=GGI_Xlib_putbox;
	vis->opdraw->copybox=GGI_Xlib_copybox;
	vis->opdraw->getbox=GGI_Xlib_getbox;
	vis->opdraw->fillscreen=GGI_Xlib_fillscreen;
		/* text */
/*	Not operational yet. */
/*	vis->opdraw->putc=GGI_Xlib_putc; */
#endif /* GGI_XLIB_TARGET */
        
	ggiIndicateChange(vis, GGI_CHG_APILIST);

	return 0;
}

int GGI_X_setmode(ggi_visual *vis,ggi_mode *tm)
{
	struct Xhooks *priv=LIBGGI_PRIVATE(vis);
	XSizeHints hint;
	XVisualInfo vinfo;
	int newwin = 1;
	int rc, i;
	
	if ((rc=GGI_X_checkmode(vis,tm))) return rc;

	ggLock(priv->XLibLock);

#ifdef GGI_X_TARGET
	MANSYNC_ignore(vis);
#endif /* GGI_X_TARGET */

	_GGIbasiccheck(vis, tm, &vinfo);
	
	/* Fill in ggi_pixelformat shifts */
	memset(LIBGGI_PIXFMT(vis), 0, sizeof(ggi_pixelformat));
	LIBGGI_PIXFMT(vis)->red_mask   = vinfo.red_mask;
	LIBGGI_PIXFMT(vis)->green_mask = vinfo.green_mask;
	LIBGGI_PIXFMT(vis)->blue_mask  = vinfo.blue_mask;

	/* How much to shift _down_ a 32 bit value.*/
	LIBGGI_PIXFMT(vis)->red_shift 
		= _ggi_mask2shift(LIBGGI_PIXFMT(vis)->red_mask);
	LIBGGI_PIXFMT(vis)->green_shift
		= _ggi_mask2shift(LIBGGI_PIXFMT(vis)->green_mask);
	LIBGGI_PIXFMT(vis)->blue_shift
		= _ggi_mask2shift(LIBGGI_PIXFMT(vis)->blue_mask);

	LIBGGI_PIXFMT(vis)->depth = GT_DEPTH(tm->graphtype);
	LIBGGI_PIXFMT(vis)->size  = GT_SIZE(tm->graphtype);
	if (GT_SCHEME(tm->graphtype) == GT_PALETTE) {
		LIBGGI_PIXFMT(vis)->clut_mask
			= (1 << GT_DEPTH(tm->graphtype)) - 1;
	} else {
		LIBGGI_PIXFMT(vis)->clut_mask = 0;
	}

	LIBGGI_PIXFMT(vis)->stdformat = 0;
	/* FIXME ! check prerequisites right ! */
	switch(tm->graphtype)
	{
		case GT_CONSTRUCT(8, GT_PALETTE, 8):
			LIBGGI_PIXFMT(vis)->stdformat=GGI_DB_STD_8a8i8;
			break;
		case GT_CONSTRUCT(15, GT_TRUECOLOR, 16):
			LIBGGI_PIXFMT(vis)->stdformat=GGI_DB_STD_16a16r5g5b5A1;
			break;
		case GT_CONSTRUCT(16, GT_TRUECOLOR, 16):
			LIBGGI_PIXFMT(vis)->stdformat=GGI_DB_STD_16a16r5g6b5;
			break;
		case GT_CONSTRUCT(24, GT_TRUECOLOR, 24):
			LIBGGI_PIXFMT(vis)->stdformat=GGI_DB_STD_24a8b8g8r8;
			break;
		case GT_CONSTRUCT(24, GT_TRUECOLOR, 32):
			LIBGGI_PIXFMT(vis)->stdformat=GGI_DB_STD_32a32b8g8r8A8;
			break;
	}
	_ggi_build_pixfmt(LIBGGI_PIXFMT(vis));

#ifdef GGI_X_TARGET
	priv->xoff   = priv->yoff = 0;
	priv->ysplit = tm->visible.y;
	priv->viswidth  = tm->visible.x;
	priv->visheight = tm->visible.y;

	_GGI_X_freedbs(vis, priv);
#endif /* GGI_X_TARGET */

	if (priv->wintype == GGIX_NORMAL) {
		if (priv->window != RootWindow(priv->display, priv->screen)) {
			if (vinfo.visualid == priv->visual.visualid) {
				newwin = 0;
			} else {
				XDestroyWindow(priv->display, priv->window);
			}
		}
		priv->visual.visualid = vinfo.visualid;
		if (newwin) {
			priv->window = XCreateWindow(priv->display,
				RootWindow(priv->display,priv->screen),
				0, 0, tm->visible.x, tm->visible.y, 0,
				priv->visual.depth, priv->visual.class,
				priv->visual.visual, 0, NULL);
		}
	}
	DPRINT_MODE("X: has window 0x%x\n", priv->window);

	/* Fill in hint structure. Minimal window until we know better. */
	hint.x      = hint.y      = 0;
	hint.width  = tm->visible.x;
	hint.height = tm->visible.y;
	hint.flags  = PSize | PMinSize | PMaxSize;
	hint.min_width = tm->visible.x;
	hint.min_height = tm->visible.y;
	hint.max_width = tm->visible.x;
	hint.max_height = tm->visible.y;
  
	/* Set WM hints and titles */
	XSetStandardProperties(priv->display, priv->window, "GGI-on-X",
			       "GGI-on-X", None, NULL, 0, &hint);

	XResizeWindow(priv->display, priv->window,
		      tm->visible.x, tm->visible.y);
	DPRINT_MODE("X: Resize\n");

#ifdef GGI_X_TARGET
#ifdef HAVE_SHM
	if (priv->have_shm) {
		for(i = 0; i<tm->frames; i++) {
			void *fbaddr;
			DPRINT_MODE("X: Creating shm image #%d\n", i);

			priv->ximage = XShmCreateImage(
				priv->display, vinfo.visual, vinfo.depth,
				ZPixmap, 
				0, 
				&(priv->shminfo[i]),
				tm->virt.x,tm->virt.y);

			priv->shminfo[i].shmid = 
				shmget(IPC_PRIVATE, (unsigned int)
				       (tm->virt.x*tm->virt.y*vinfo.depth + 7)
				       / 8, IPC_CREAT | 0777);

			fbaddr = priv->shminfo[i].shmaddr
				= priv->ximage->data =
				shmat(priv->shminfo[i].shmid,0,0);
			priv->shminfo[i].readOnly=False;
	
			DPRINT_MODE("X: shmat success at %p.\n", fbaddr);

			/* Check if XShm is available */
			/* FIXME: This is a nasty hack to do global locking */
			while (curvis != NULL) {
				ggUSleep(10000);
			}
			curvis = vis;

			priv->shmerror = 0;
			priv->oldshmerrorhandler
				= XSetErrorHandler(shmerrorhandler);
			XShmAttach(priv->display, &(priv->shminfo[i]));

			XSync(priv->display,0);
			XSetErrorHandler(priv->oldshmerrorhandler);

			if (priv->shmerror) {
				if (fbaddr != NULL) {
					shmdt(fbaddr);
				}
				if (priv->ximage) {
					XDestroyImage(priv->ximage);
					priv->ximage=NULL;
				}
				priv->shminfo[i].shmid = -1;
				priv->have_shm = 0;
				DPRINT_MODE("X: XShmAttach failed - trying without shm\n");
				break;
			} else {
				shmctl(priv->shminfo[i].shmid, IPC_RMID, 0);
				DPRINT_MODE("X: ShmImage #%d allocated\n", i);
				priv->ximage_list[i] = priv->ximage;
			}
			curvis = NULL;
		}
	}

	if (! priv->have_shm)
#endif	/* HAVE_SHM */
	{
		for (i = 0; i < tm->frames; i++) {
			void *fbaddr = _ggi_malloc((tm->virt.x * tm->virt.y
						    * vinfo.depth + 7) / 8);
			DPRINT_MODE("X: Buffer allocated %p\n", fbaddr);

			priv->ximage_list[i] = XCreateImage(
				priv->display, vinfo.visual, vinfo.depth,
				ZPixmap, /* format */
				0, 	 /* offset */
				fbaddr,	/* data */
				tm->virt.x,tm->virt.y, /* size */
				8,	/* bitmap_pad*/
				0);
			DPRINT_MODE("X: Image #%d allocated\n", i);
		}
	}
	/* Set up directbuffers */
	for (i = 0; i < tm->frames; i++) {
		LIBGGI_APPLIST(vis)->last_targetbuf
			= _ggi_db_add_buffer(LIBGGI_APPLIST(vis), 
					     _ggi_db_get_new());
		LIBGGI_APPBUFS(vis)[i]->frame = i;
		LIBGGI_APPBUFS(vis)[i]->type
			= GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
		LIBGGI_APPBUFS(vis)[i]->read = LIBGGI_APPBUFS(vis)[i]->write
			= priv->ximage_list[i]->data;
		LIBGGI_APPBUFS(vis)[i]->layout = blPixelLinearBuffer;
		LIBGGI_APPBUFS(vis)[i]->buffer.plb.stride
			= priv->ximage_list[i]->bytes_per_line;
		LIBGGI_APPBUFS(vis)[i]->buffer.plb.pixelformat
			= LIBGGI_PIXFMT(vis);
	}
	LIBGGI_APPLIST(vis)->first_targetbuf
		= LIBGGI_APPLIST(vis)->last_targetbuf - (tm->frames-1);
	priv->ximage = priv->ximage_list[0];

#endif /* GGI_X_TARGET */

	if (newwin) {
		XEvent event;
#ifdef GGI_XLIB_TARGET
		XSetWindowAttributes attrib;
#endif

		if (priv->cmap) XFreeColormap(priv->display,priv->cmap);
		if (vis->palette) free(vis->palette);

		if (priv->gc) XFreeGC(priv->display, priv->gc);
		priv->gc = XCreateGC(priv->display, priv->window, 0, 0);
		DPRINT_MODE("X GC allocated.\n");
		
		XSync(priv->display, 0);

		if (priv->wintype != GGIX_ROOT) {
			DPRINT_MODE("X: About to map\n");
			/* Map window. */
			XSelectInput(priv->display, priv->window,
				     ExposureMask);
			XMapRaised(priv->display, priv->window);

			/* Wait for window to become mapped */
			XNextEvent (priv->display, &event);
			DPRINT_MODE("X: Window Mapped\n");
			
			/* Select input events to listen for */
			XSelectInput(priv->display, priv->window, 
				     KeyPressMask | KeyReleaseMask |
				     ButtonPressMask | ButtonReleaseMask |
				     EnterWindowMask | LeaveWindowMask |
				     ExposureMask | PointerMotionMask);
		}

		if (GT_SCHEME(tm->graphtype) == GT_PALETTE) {
			/* Create X colormap */
			priv->cmap
				= XCreateColormap(priv->display, priv->window, 
						  vinfo.visual, AllocAll);
			priv->nocols = 1 << GT_DEPTH(tm->graphtype);
			
			vis->palette = _ggi_malloc(sizeof(ggi_color)
						   * priv->nocols);
		} else {
			priv->cmap
				= XCreateColormap(priv->display, priv->window,
						  vinfo.visual, AllocNone);
		}

#ifdef GGI_XLIB_TARGET
		if (priv->tempgc) XFreeGC(priv->display, priv->tempgc);
		priv->tempgc = XCreateGC(priv->display, priv->window, 0, 0);
		DPRINT_MODE("X-lib temp GC allocated.\n");

		/* Turn on backing store */
		attrib.backing_store = Always;
		XChangeWindowAttributes(priv->display, priv->window,
					CWBackingStore, &attrib);
#endif /* GGI_XLIB_TARGET */
	}

	/* FIXME: X/Xlib target should support any other modes X supports
	   besides GT_8BIT, etc. */
	if (GT_SCHEME(tm->graphtype) == GT_PALETTE) {
		Colormap defcmap;
		XColor color_cell;

		/* get the deafult color map (i.e. the shared one) 
		   (minimize color flashing between windows) 
		   (Thanks to Wouter for this code.) */
		defcmap = DefaultColormap(priv->display, priv->screen);

		/* Fill the colormap with the original colors */
		for (i=0; i<priv->nocols; i++) {
			color_cell.pixel = i;
			color_cell.flags = DoRed | DoGreen | DoBlue;
			XQueryColor(priv->display, defcmap, &color_cell);
			XStoreColor(priv->display, priv->cmap, &color_cell);

			vis->palette[i].r = color_cell.red;
			vis->palette[i].g = color_cell.green;
			vis->palette[i].b = color_cell.blue;
		}

		priv->cmap_first=256;
		priv->cmap_last=0;
		 
		DPRINT_MODE("X: copied default colormap into private colormap (%x)\n",
			    priv->cmap);
	}

	ggUnlock(priv->XLibLock);

	GGI_X_flush(vis, 1);
	DPRINT_MODE("X: Flush\n");
	
	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));

	rc = _GGIdomode(vis);
	
	/* Tell inputlib about the new window */
	{
		gii_event ev;
		gii_xwin_cmddata_setparam *data
			= (gii_xwin_cmddata_setparam *) &ev.cmd.data;
		ev.cmd.size = sizeof(gii_cmd_event);
		ev.cmd.type = evCommand;
		ev.cmd.target = priv->inp->origin;
		ev.cmd.code = GII_CMDCODE_XWINSETPARAM;
		data->win = priv->window;
		data->ptralwaysrel = 0;

		giiEventSend(priv->inp, &ev);
	}
#ifdef GGI_X_TARGET
	MANSYNC_cont(vis);
#endif /* GGI_X_TARGET */

	return rc;
}
