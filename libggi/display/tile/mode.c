/* 
   Copyright (C) 1998 Steve Cheng <steve@ggi-project.org>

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

#include "tilevisual.h"
#include "../common/mansync.inc"

int GGIflush_db(ggi_visual *vis)
{
	struct TileHooks *tilehook = LIBGGI_PRIVATE(vis);
	int i, width, height;
	ggi_visual_t currvis;

#if 0
	if (tilehook->flushlock++!=0)
		{tilehook->flushlock--;return -EAGAIN;}		/* FIXME use spinlocks here !*/

	for(i = 0; i<tilehook->numvis; i++) {
		currvis = tilehook->vislist[i];
		width = tilehook->vis_sizes[i].x;
		height = tilehook->vis_sizes[i].y;
		
		ggiGetBox(vis, 
			tilehook->vis_origins[i].x+tilehook->xoff, 
			tilehook->vis_origins[i].y+tilehook->yoff,
			width, height, tilehook->buf);
		ggiPutBox(currvis, 0, 0, width, height, tilehook->buf);

#else

	/* This is a better CrossBlit. 
	*/

	int rowadd, stride;
	uint8 *buf;
		
	if (tilehook->flushlock++!=0)
		{tilehook->flushlock--;return -EAGAIN;}		/* FIXME use spinlocks here !*/

	rowadd = (LIBGGI_PIXFMT(vis)->size+7)/8/sizeof(uint8);
	stride = LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride;

	for(i = 0; i<tilehook->numvis; i++) {
		currvis = tilehook->vislist[i];
		width = tilehook->vis_sizes[i].x;
		height = tilehook->vis_sizes[i].y - 1;

		buf = (uint8*)LIBGGI_CURWRITE(vis) +
				stride * (tilehook->vis_origins[i].y + tilehook->yoff + height) +
				rowadd * (tilehook->vis_origins[i].x + tilehook->xoff);

		do {
			ggiPutHLine(currvis, 0, height, width, buf);
			buf -= stride;
		} while(height--);
#endif

		ggiFlush(currvis);
	}
	
	tilehook->flushlock--;		/* FIXME Spinlocks ... */

	return 0;
}

int GGIgetapi(ggi_visual *vis, int num, char *apiname, char *arguments)
{
	int depth;

	switch(num) {
		case 0:
			strcpy(apiname, "display-tile");
			strcpy(arguments, "");
			return 0;
		case 1:
			strcpy(apiname, "generic-stubs");
			strcpy(arguments, "");
			return 0;
		case 2:
			if(!TILE_PRIV(vis)->use_db)
				return -1;

			switch(LIBGGI_MODE(vis)->graphtype)
			{
			  case GT_1BIT : depth=1;break;
			  case GT_4BIT : depth=4;break;
			  case GT_8BIT : depth=8;break;
			  case GT_15BIT: depth=15;break;
			  case GT_16BIT: depth=16;break;
			  case GT_24BIT: depth=24;break;
			  case GT_32BIT: depth=32;break;
			  case GT_TEXT16: depth=16;break;
			  case GT_TEXT32: depth=32;break;
			  default: return -1;
			}

			if(LIBGGI_MODE(vis)->graphtype==GT_TEXT16 || LIBGGI_MODE(vis)->graphtype==GT_TEXT32)
				sprintf(apiname, "generic-text-%d", depth);
			else
				sprintf(apiname, "generic-linear-%d", depth);

			strcpy(arguments, "");
			return 0;
	}

	return -1;
}


static int _GGIdomode(ggi_visual *vis)
{
	int err, id;
	char sugname[256];
	char args[256];

	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);

	for(id=1;0==GGIgetapi(vis,id,sugname,args);id++) {
		err=(_ggiOpenDL(vis,sugname,args)==NULL);

		if (err) {
			fprintf(stderr,"display-tile: Can't open the %s (%s) library.\n",
				sugname, args);
			return err;
		} else {
			DPRINT("Success in loading %s (%s)\n", sugname, args);
		}
	}

	if(!TILE_PRIV(vis)->use_db) {
		vis->opdraw->_drawpixel=_GGIdrawpixel;
		vis->opdraw->drawpixel=GGIdrawpixel;
		vis->opdraw->putpixel=GGIputpixel;
		vis->opdraw->getpixel=GGIgetpixel;

		vis->opdraw->_drawhline=_GGIdrawhline;
		vis->opdraw->drawhline=GGIdrawhline;
		vis->opdraw->puthline=GGIputhline;
		vis->opdraw->gethline=GGIgethline;

		vis->opdraw->_drawvline=_GGIdrawvline;
		vis->opdraw->drawvline=GGIdrawvline;
		vis->opdraw->putvline=GGIputvline;
		vis->opdraw->getvline=GGIgetvline;

		vis->opdraw->drawbox=GGIdrawbox;
		vis->opdraw->putbox=GGIputbox;
		vis->opdraw->getbox=GGIgetbox;

		vis->opdraw->copybox=GGIcopybox;
		vis->opdraw->fillscreen=GGIfillscreen;

#if 0
		vis->opdraw->drawline=GGIdrawline;
		vis->opdraw->putc=GGIputc;
		vis->opdraw->puts=GGIputs;
#endif

		vis->opgc->gcchanged=GGIgcchanged;
	} 
	else {
		vis->opdraw->setorigin=GGIsetorigin;
	}

	vis->opcolor->mapcolor=GGImapcolor;
	vis->opcolor->unmappixel=GGIunmappixel;
	vis->opcolor->setpalvec=GGIsetpalvec;
	vis->opcolor->getpalvec=GGIgetpalvec;

	if (LIBGGI_MODE(vis)->graphtype==GT_8BIT) {
		vis->opcolor->mapcolor=GGImapcolor;
		vis->opcolor->setpalvec=GGIsetpalvec;
		vis->opcolor->getpalvec=GGIgetpalvec;
	}

	return 0;
}

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	struct TileHooks *tilehook;
	int depth, i;
	/*int, currbuf, maxbuf=0;*/
	ggi_visual_t currvis;
	ggi_mode sugmode;

	if(GGIcheckmode(vis, tm))
		return -1;
		
	tilehook=LIBGGI_PRIVATE(vis);

	/* Use ggiGT2BPP() ? It doesn't do text modes. */
	switch(tm->graphtype)
	{
	  case GT_1BIT : depth=1;break;
	  case GT_4BIT : depth=4;break;
	  case GT_8BIT : depth=8;break;
	  case GT_15BIT: depth=16;break;
	  case GT_16BIT: depth=16;break;
	  case GT_24BIT: depth=24;break;
	  case GT_32BIT: depth=32;break;
	  case GT_TEXT16: depth=16;break;
	  case GT_TEXT32: depth=32;break;
	  default:
	  	fprintf(stderr, "display-tile: Unknown graphtype!\n");
	  	return GGI_DL_ERROR;
	}

	if(tilehook->use_db) {
		char *fbaddr;
		int size;

		if (!MANSYNC_ISASYNC(vis))
			_mansync_ignore(vis);

		tilehook->xoff=tilehook->yoff=0;

		_GGIfreedbs(vis);

		size = (GT_SIZE(tm->graphtype)+7)/8 * tm->virt.x * tm->virt.y;
		if(!(fbaddr = malloc(size))) {
			fprintf(stderr, "display-tile: Out of memory for framebuffer!\n");
			return GGI_DL_ERROR;
		}

		/* Set up a DirectBuffer */
		_ggi_db_add_buffer(LIBGGI_APPLIST(vis), _ggi_db_get_new());
		LIBGGI_APPBUFS(vis)[0]->frame = 0;
		LIBGGI_APPBUFS(vis)[0]->type = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
		LIBGGI_APPBUFS(vis)[0]->read = LIBGGI_APPBUFS(vis)[0]->write = fbaddr;
		LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
		LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride
			= (GT_SIZE(tm->graphtype)+7)/8 * tm->virt.x;
	}
	
	for(i = 0; i<tilehook->numvis; i++) {
		currvis = tilehook->vislist[i];
		sugmode = *tm;
		sugmode.visible.x = tilehook->vis_sizes[i].x;
		sugmode.visible.y = tilehook->vis_sizes[i].y;
		sugmode.virt.x=sugmode.virt.y=GGI_AUTO;

		currvis->opdisplay->setmode(currvis, &sugmode);

		ggiSetOrigin(currvis,0,0);

		ggiSetGCForeground(currvis,0);
		ggiSetGCBackground(currvis,0);
		ggiSetGCClipping(currvis,0,0,sugmode.virt.x,sugmode.virt.y);

		ggiFillscreen(currvis);

		if(!tilehook->use_db) {
			/* Adjust clipping rectangle for mode dimensions. */
		
			tilehook->vis_clipbr[i].x = tilehook->vis_origins[i].x + tilehook->vis_sizes[i].x;
			if(tilehook->vis_clipbr[i].x > tm->virt.x)
				tilehook->vis_clipbr[i].x = tm->virt.x;

			tilehook->vis_clipbr[i].y = tilehook->vis_origins[i].y + tilehook->vis_sizes[i].y;
			if(tilehook->vis_clipbr[i].y > tm->virt.y)
				tilehook->vis_clipbr[i].y = tm->virt.y;
		}

#if 0
		/* This is to determine the largest buffer size needed for copybox */
		currbuf = tilehook->vis_sizes[i].x * tilehook->vis_sizes[i].y;
		if(currbuf > maxbuf) maxbuf=currbuf;
	}

	if (tilehook->buf) {
		free(tilehook->buf);
		tilehook->buf=NULL;
	}
	
	tilehook->buf = _ggi_malloc(maxbuf*depth/8);
	if(!tilehook->buf) {
		fprintf(stderr, "display-tile: Out of memory for copybox buffer\n");
		return GGI_DL_ERROR;
#endif
	}

	/* Assume first visual's pixelformat properties */
	LIBGGI_PIXFMT(vis) = LIBGGI_PIXFMT(tilehook->vislist[0]);

	if(tilehook->use_db) {
		LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

		if(!(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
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
	}
	
	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));

	return _GGIdomode(vis);
}

/**********************************/
/* check any mode (text/graphics) */
/**********************************/
int GGIcheckmode(ggi_visual *vis,ggi_mode *tm)
{
	int i;
	struct TileHooks *tilehook;
	ggi_mode sugmode;
	
	if (vis==NULL) {
		DPRINT("Visual==NULL\n");
		return -1;
	}
	
	tilehook=LIBGGI_PRIVATE(vis);
							
	/* Find out the "bounding rectangle" for GGI_AUTO values */
	if(tm->virt.x==GGI_AUTO) {
		int x;
		tm->virt.x=0;
		for(i = 0; i<tilehook->numvis; i++) {
			x = tilehook->vis_origins[i].x+tilehook->vis_sizes[i].x;
			if(x > tm->virt.x)
				tm->virt.x = x;
		}
	}
	if(tm->virt.y==GGI_AUTO) {
		int y;
		tm->virt.y=0;
		for(i = 0; i<tilehook->numvis; i++) {
			y = tilehook->vis_origins[i].y+tilehook->vis_sizes[i].y;
			if(y > tm->virt.y)
				tm->virt.y = y;
		}
	}

	/* We ignore visible size */
	if(tm->visible.x==GGI_AUTO)
		tm->visible.x=tm->virt.x;
	if(tm->visible.y==GGI_AUTO)
		tm->visible.y=tm->virt.y;

	for(i = 0; i<tilehook->numvis; i++) {
		/* Note that we don't use ggiCheckGraphMode() since we don't want 
		   GGI_AUTO to be substituted by LIBGGI_DEFMODE values */
		   
		sugmode.frames=1;
		sugmode.visible.x=tilehook->vis_sizes[i].x;
		sugmode.visible.y=tilehook->vis_sizes[i].y;
		sugmode.virt.x=sugmode.virt.y=GGI_AUTO;
		sugmode.size.x=sugmode.size.y=GGI_AUTO;
		sugmode.graphtype=tm->graphtype;
		sugmode.dpp=tm->dpp;

		if(tilehook->vislist[i]->opdisplay->checkmode(tilehook->vislist[i], &sugmode)) {
			/* Forget searching all visuals for the source of error,
			   it's way too complicated. Just say fail with impossible mode */
			memset(tm, 0, sizeof(ggi_mode));
			return -1;
		}
		
		/* Just hope this works :( */
		if(tm->graphtype==GGI_AUTO)
			tm->graphtype = sugmode.graphtype;
	}

	return 0;
}

/************************/
/* get the current mode */
/************************/
int GGIgetmode(ggi_visual *vis,ggi_mode *tm)
{
	DPRINT("In GGIgetmode(%p,%p)\n",vis,tm);
	if (vis==NULL)
		return -1;

	memcpy(tm,LIBGGI_MODE(vis),sizeof(ggi_mode));
	return 0;
}

/*************************/
/* set the current flags */
/*************************/
int GGIsetflags(ggi_visual *vis,ggi_flags flags)
{
	struct TileHooks *tilehook = TILE_PRIV(vis);

	LIBGGI_FLAGS(vis)=flags;

	if(tilehook->use_db)
		MANSYNC_SETFLAGS(vis,flags)
	else {
		int i;
		for(i = 0; i<tilehook->numvis; i++)
			ggiSetFlags(tilehook->vislist[i], flags);
	}	

	return 0;
}

int GGIsetorigin(ggi_visual *vis,int x,int y)
{
	struct TileHooks *tilehook=LIBGGI_PRIVATE(vis);
	ggi_mode *mode=LIBGGI_MODE(vis);

	if ( x<0 || x> mode->virt.x-mode->visible.x ||
	     y<0 || y> mode->virt.y-mode->visible.y )
	     return -EINVAL;

	tilehook->xoff=x;
	tilehook->yoff=y;

	vis->origin_x=x;
	vis->origin_y=y;
	
	ggiFlush(vis);

	return 0;
}
