/* 
   Graphics library for GGI. Mode management.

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

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

#include "aavisual.h"
#include "../common/mansync.inc"

int GGIgetapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
{
	switch(num) {
		case 0: strcpy(apiname  ,"display-aa");
			strcpy(arguments,"");
			return 0;
		case 1: strcpy(apiname ,"generic-stubs");
			strcpy(arguments,"");
			return 0;
		case 2:
			if(LIBGGI_MODE(vis)->graphtype!=GT_8BIT)
				return -1;

			sprintf(apiname, "generic-linear-8");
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

	for(id=1;0==GGIgetapi(vis,id,sugname,args);id++) {
		err=(_ggiOpenDL(vis,sugname,args)==NULL);
		if (err) {
			fprintf(stderr,"display-aa: Can't open the %s (%s) library.\n",
				sugname,args);
			/* In our special case, fail is always fatal. */
			return err;
		} else {
			DPRINT("Success in loading %s (%s)\n",sugname,args);
		}
	}

	/* Override the color operations for 8 bit palette. */
	if (AA_PRIV(vis)->colormap) { 
		free(AA_PRIV(vis)->colormap);AA_PRIV(vis)->colormap=NULL;
	}

	if (LIBGGI_MODE(vis)->graphtype==GT_8BIT) {

		int x;
		AA_PRIV(vis)->nocols=256;
		AA_PRIV(vis)->colormap=_ggi_malloc(256*sizeof(ggi_color));
		for(x=0;x<AA_PRIV(vis)->nocols;x++)
		{
			AA_PRIV(vis)->colormap[x].r=((x&0xe0)>>5)*0x2492;
			AA_PRIV(vis)->colormap[x].g=((x&0x1c)>>2)*0x2492;
			AA_PRIV(vis)->colormap[x].b=((x&0x03)   )*0x5555;
		}
		vis->opcolor->mapcolor=GGImapcolor;
		vis->opcolor->setpalvec=GGIsetpalvec;
		vis->opcolor->getpalvec=GGIgetpalvec;
		vis->opcolor->unmappixel=GGIunmappixel;
		/* This is just to trigger the initial setup. */
		GGIsetpalvec(vis,0,256,AA_PRIV(vis)->colormap);
	}

	return 0;
}

int GGIflush(ggi_visual *vis)
{
	struct AAhooks *aahook = AA_PRIV(vis);
	
	if (aahook->lock++!=0) 
		{aahook->lock--;return -EAGAIN;}	/* FXIME use spinlocks here !*/
	
	aa_renderpalette(aahook->context,aahook->pal, &aa_defrenderparams, 0, 0, 
			aa_scrwidth(aahook->context), aa_scrheight(aahook->context));
	aa_flush(aahook->context);

	aahook->lock--;	/* FIXME Spinlocks ... */

	return 0;
}

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	struct AAhooks *aahook; 
	
	if(GGIcheckmode(vis, tm))
		return -1;

	aahook=LIBGGI_PRIVATE(vis);

	if (!MANSYNC_ISASYNC(vis))
		_mansync_ignore(vis);

	_GGIfreedbs(vis);

	aa_defparams.width  = tm->virt.x/2;
	aa_defparams.height = tm->virt.y/2;
	
    	aahook->context=aa_autoinit(&aa_defparams);

	if(!aahook->context)
		return -1;

	tm->visible.x = tm->virt.x=aa_imgwidth (aahook->context);
	tm->visible.y = tm->virt.y=aa_imgheight(aahook->context);

	/* Fill in ggi_pixelformat; FIXME shifts, get from X */
	LIBGGI_PIXFMT(vis)->depth = GT_DEPTH(tm->graphtype);
	LIBGGI_PIXFMT(vis)->size = GT_SIZE(tm->graphtype);
	LIBGGI_PIXFMT(vis)->clut_mask = 0xFF;

	_ggi_db_add_buffer(&LIBGGI_DBLIST(vis)->app, _ggi_db_get_new());
	LIBGGI_APPBUFS(vis)[0]->frame = 0;
	LIBGGI_APPBUFS(vis)[0]->type = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_APPBUFS(vis)[0]->read = 
	LIBGGI_APPBUFS(vis)[0]->write = aa_image(aahook->context);
	LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride = tm->virt.x;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

	aa_autoinitkbd(aahook->context,AA_SENDRELEASE);
	aa_autoinitmouse(aahook->context,AA_MOUSEALLMASK);
	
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
	
	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));

	return _GGIdomode(vis);
}

/**********************************/
/* check any mode (text/graphics) */
/**********************************/
int GGIcheckmode(ggi_visual *vis,ggi_mode *tm)
{
	int err = 0;

	if (vis==NULL)
		return -1;
	
	if(tm->graphtype==GT_AUTO) tm->graphtype=GT_8BIT;
	if(tm->graphtype!=GT_8BIT) err = -1;


	/* This is the *image* size, not the device dimensions!
	   Default is 80x25, like aalib itself, and every four pixels to one char */

	if(tm->visible.x==GGI_AUTO)
		tm->visible.x = tm->virt.x==GGI_AUTO? 80*2 : tm->virt.x;
	if(tm->visible.y==GGI_AUTO)
		tm->visible.y = tm->virt.y==GGI_AUTO? 25*2 : tm->virt.y;


	if(	(tm->virt.x!=tm->visible.x && tm->virt.x!=GGI_AUTO) ||
		(tm->virt.y!=tm->visible.y && tm->virt.y!=GGI_AUTO)) {
		err = -1;
	}

	tm->virt.x = tm->visible.x;
	tm->virt.y = tm->visible.y;

	if(     (tm->dpp.x!=1 && tm->dpp.x!=GGI_AUTO) ||
		(tm->dpp.y!=1 && tm->dpp.y!=GGI_AUTO)) {
		err = -1;
	}
	tm->dpp.x = tm->dpp.y = 1;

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
