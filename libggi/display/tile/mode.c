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
#include <signal.h>
#include <sys/time.h>
#include <sys/wait.h>

#include "tilevisual.h"

static int _GGIdoflush(ggi_visual *vis)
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

	rowadd = (LIBGGI_FB_BPP(vis)+7)/8/sizeof(uint8);
	stride = LIBGGI_MODE(vis)->virt.x * rowadd;

	for(i = 0; i<tilehook->numvis; i++) {
		currvis = tilehook->vislist[i];
		width = tilehook->vis_sizes[i].x;
		height = tilehook->vis_sizes[i].y;

		buf = (uint8*)LIBGGI_FB_LINEAR(vis) +
				stride * (tilehook->vis_origins[i].y + tilehook->yoff + height - 1) +
				rowadd * (tilehook->vis_origins[i].x + tilehook->xoff);

		while(height--) {
			ggiPutHLine(currvis, 0, height, width, buf);
			buf -= stride;
		}
#endif

		ggiFlush(currvis);
	}
	
	tilehook->flushlock--;		/* FIXME Spinlocks ... */

	return 0;
}

/* Weird code stolen from X target to flush periodically from separate process */

static ggi_visual *_vis;

static void _doflush_SYNC(int unused)
{
	signal(SYNCSIGNAL,_doflush_SYNC);
	_GGIdoflush(_vis);
}

int db_GGIflush(ggi_visual *vis)
{
	struct TileHooks *tilehook=LIBGGI_PRIVATE(vis);

	if (tilehook->isasync && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
	switch (tilehook->syncpid = fork()) {
	case 0: {
	    int ppid = getppid();
	    while(1) {
		usleep(1000000/SYNCFPS);
		if (kill(ppid, SYNCSIGNAL) != 0)
		    _exit(0);
	    }
	} break;
	case -1:
	    break;
	default:
	    tilehook->oldsynchandler = signal(SYNCSIGNAL,_doflush_SYNC);
	    tilehook->isasync = 0;
	    break;
	}
	} else if (!tilehook->isasync && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		signal(SYNCSIGNAL,tilehook->oldsynchandler);
	kill(tilehook->syncpid, SIGKILL);
	waitpid(tilehook->syncpid, NULL, 0);
		tilehook->isasync = 1;
	}
	return _GGIdoflush(vis);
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

	_ggiSetupMode(vis);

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
		vis->op2d->_drawpixel=_GGIdrawpixel;
		vis->op2d->drawpixel=GGIdrawpixel;
		vis->op2d->putpixel=GGIputpixel;
		vis->op2d->getpixel=GGIgetpixel;

		vis->op2d->_drawhline=_GGIdrawhline;
		vis->op2d->drawhline=GGIdrawhline;
		vis->op2d->puthline=GGIputhline;
		vis->op2d->gethline=GGIgethline;

		vis->op2d->_drawvline=_GGIdrawvline;
		vis->op2d->drawvline=GGIdrawvline;
		vis->op2d->putvline=GGIputvline;
		vis->op2d->getvline=GGIgetvline;

		vis->op2d->drawbox=GGIdrawbox;
		vis->op2d->putbox=GGIputbox;
		vis->op2d->getbox=GGIgetbox;

		vis->op2d->copybox=GGIcopybox;
		vis->op2d->fillscreen=GGIfillscreen;

#if 0
		vis->op2d->drawline=GGIdrawline;
		vis->op2d->putc=GGIputc;
		vis->op2d->puts=GGIputs;
#endif

		vis->opgc->gcchanged=GGIgcchanged;
	} 
	else {
		vis->op2d->setorigin=GGIsetorigin;
	}

	vis->opcolor->mapcolor=GGImapcolor;
	vis->opcolor->unmappixel=GGIunmappixel;
	vis->opcolor->setpalvec=GGIsetpalvec;
	vis->opcolor->getpalvec=GGIgetpalvec;

	/* This is just to trigger the initial setup. */
	if (LIBGGI_MODE(vis)->graphtype==GT_8BIT) {
		int x;
		ggi_color *_GGIcolormap=malloc(256*sizeof(ggi_color));
		for(x=0;x<256;x++)
		{
			_GGIcolormap[x].r=((x&0xe0)>>5)*0x2492;
			_GGIcolormap[x].g=((x&0x1c)>>2)*0x2492;
			_GGIcolormap[x].b=((x&0x03)   )*0x5555;
		}
		vis->opcolor->mapcolor=GGImapcolor;
		vis->opcolor->setpalvec=GGIsetpalvec;
		vis->opcolor->getpalvec=GGIgetpalvec;
		GGIsetpalvec(vis,0,256,_GGIcolormap);
		free(_GGIcolormap);
	}

	return 0;
}

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	struct TileHooks *tilehook;
	int depth, i, currbuf, maxbuf=0;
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
		if (!(tilehook->isasync))
			signal(SYNCSIGNAL, SIG_IGN);
		
		tilehook->xoff=tilehook->yoff=0;

		if (LIBGGI_FB_LINEAR(vis)) {
			free(LIBGGI_FB_LINEAR(vis));
			LIBGGI_FB_LINEAR(vis)=NULL;
			LIBGGI_FB_LINEAR_SIZE(vis)=0;
		}

		LIBGGI_FB_LINEAR_SIZE(vis) = tm->virt.x * tm->virt.y * depth/8;
		LIBGGI_FB_LINEAR(vis) = malloc(LIBGGI_FB_LINEAR_SIZE(vis));
		if(!LIBGGI_FB_LINEAR(vis)) {
			fprintf(stderr, "display-tile: Out of memory for framebuffer\n");
			return GGI_DL_ERROR;
		}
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

		/* This is to determine the largest buffer size needed for copybox */
		currbuf = tilehook->vis_sizes[i].x * tilehook->vis_sizes[i].y;
		if(currbuf > maxbuf) maxbuf=currbuf;
	}

	if (tilehook->buf) {
		free(tilehook->buf);
		tilehook->buf=NULL;
	}
	
	/* Might be able to optimize better with a buffer ...
	*/
	tilehook->buf = malloc(maxbuf*depth/8);
	if(!tilehook->buf) {
		fprintf(stderr, "display-tile: Out of memory for copybox buffer\n");
		return GGI_DL_ERROR;
	}

	if(tilehook->use_db) {
		_GGIdoflush(_vis=vis);
	
		if (!(tilehook->isasync))
			signal(SYNCSIGNAL,_doflush_SYNC);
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

int GGIsetorigin(ggi_visual *vis,int x,int y)
{
	struct TileHooks *tilehook=LIBGGI_PRIVATE(vis);
	ggi_mode *mode=LIBGGI_MODE(vis);

	if ( x<0 || x> mode->virt.x-mode->visible.x ||
	     y<0 || y> mode->virt.y-mode->visible.y )
	     return -EINVAL;

	tilehook->xoff=x;
	tilehook->yoff=y;
	ggiFlush(vis);

	return 0;
}
