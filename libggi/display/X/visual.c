/* 
   Graphics library for GGI.

   Copyright (C) 1995 Andreas Beck - becka@ggi-project.org
   Copyright (C) 1997 Jason McMullan - jmcc@ggi-project.org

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

#include <stdlib.h>
#include <dlfcn.h>

#include "ggi-dl.h"
#include "Xvisual.h"

#include "../mansync/mansync.h"


void _GGIfreedbs(ggi_visual *vis, struct Xhooks *xhook) {
	int i;

	for (i=LIBGGI_APPLIST(vis)->num-1; i >= 0; i--) {

		if (xhook->ximage_list[i])
			XDestroyImage(xhook->ximage_list[i]);
		xhook->ximage_list[i] = NULL;

#ifndef NO_SHM
		if (xhook->shminfo[i].shmid!=-1) {	
			XShmDetach(xhook->display, &(xhook->shminfo[i]));
			DPRINT("Detach\n");
			if (LIBGGI_APPLIST(vis)->bufs[i]->write!=NULL)
				shmdt(LIBGGI_APPLIST(vis)->bufs[i]->write);
		}
#endif

		_ggi_db_del_buffer(LIBGGI_APPLIST(vis), i);
	}
	
	xhook->ximage = NULL;
}

int GGIdlinit(ggi_visual *vis,const char *args)
{
	struct Xhooks *xinfo;
	int i;

	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	DPRINT("X-lib starting.\n");
	LIBGGI_PRIVATE(vis)=xinfo=_ggi_malloc(sizeof(struct Xhooks));
	
	xinfo->display=NULL;
	xinfo->ximage =NULL;
	xinfo->cmap=0;
	xinfo->cmap_first=256;
	xinfo->cmap_last=0;
	xinfo->window=0;
	xinfo->gc=0;
	for(i = 0; i<8; i++) {
		xinfo->ximage_list[i]=NULL;
#ifndef NO_SHM
		xinfo->shminfo[i].shmid=-1;
#endif
	}
	xinfo->have_shm=0;
	xinfo->XLibLock=0;
	xinfo->viswidth=0;
	xinfo->visheight=0;
	xinfo->relptr=0;
	xinfo->relptr_keymask = RELPTR_KEYINUSE;
	xinfo->colormap=NULL;
	
	/* We do not use the XLibLock here, as there is no concurrent thread yet. */
	
	DPRINT("X-lib wants display %s.\n",args);
	xinfo->display = XOpenDisplay(args);
	if (xinfo->display == NULL)
		return GGI_DL_ERROR;

	DPRINT("X-lib has display %s.\n",args);

#ifndef NO_SHM
	if (XShmQueryExtension(xinfo->display)) {
		
		DPRINT("Enabling use of XSHM extension.\n");
		xinfo->have_shm=1;
	}
#endif
            
	LIBGGI_SELECT_FD(vis)=LIBGGI_FD(vis)=ConnectionNumber(xinfo->display);

	xinfo->screen = DefaultScreen (xinfo->display);
	DPRINT("X-lib has screen.\n");
	DPRINT("X-lib fully up.\n");

	if(!_ggiAddDL(vis, "helper-mansync", "", GGI_DLTYPE_GLOBAL)) {
		fprintf(stderr, "display-X: Cannot load required helper-mansync!\n");
		return GGI_DL_ERROR;
	}

	_GGI_mansync_init(vis);
	
	/* Has mode management */
	vis->opdisplay->flush=GGIflush;
	vis->opdisplay->getmode=GGIgetmode;
	vis->opdisplay->setmode=GGIsetmode;
	vis->opdisplay->checkmode=GGIcheckmode;
	vis->opdisplay->getapi =GGIgetapi;
	vis->opdisplay->setflags=GGIsetflags;

	/* Has Event management */
	vis->opdisplay->eventpoll=GGIeventpoll;
	vis->opdisplay->eventread=GGIeventread;
	vis->opdisplay->seteventmask=GGIseteventmask;

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct Xhooks *xinfo;

	_GGI_mansync_deinit(vis);

	if ((xinfo=LIBGGI_PRIVATE(vis)) != NULL) {
		if (xinfo->cmap)
			XFreeColormap(xinfo->display,xinfo->cmap);
		_GGIfreedbs(vis, xinfo);
		if (xinfo->gc)
			XFreeGC(xinfo->display,xinfo->gc);
		if (xinfo->window)
			XDestroyWindow(xinfo->display,xinfo->window);
		XSync(xinfo->display,0);
		if (xinfo->display)
			XCloseDisplay(xinfo->display);

		free(xinfo);
	}
	free(LIBGGI_GC(vis));
	
	return 0;
}

#include "ggidlinit.h"
