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
#include <signal.h>

#include "aavisual.h"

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

	_ggiSetupMode(vis);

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
		AA_PRIV(vis)->colormap=malloc(256*sizeof(ggi_color));
		for(x=0;x<AA_PRIV(vis)->nocols;x++)
		{
			AA_PRIV(vis)->colormap[x].r=((x&0xe0)>>5)*0x2492;
			AA_PRIV(vis)->colormap[x].g=((x&0x1c)>>2)*0x2492;
			AA_PRIV(vis)->colormap[x].b=((x&0x03)   )*0x5555;
		}
		vis->opcolor->mapcolor=GGImapcolor;
		vis->opcolor->setpalvec=GGIsetpalvec;
		vis->opcolor->getpalvec=GGIgetpalvec;
		/* This is just to trigger the initial setup. */
		GGIsetpalvec(vis,0,256,AA_PRIV(vis)->colormap);
	}
	/* color */
	vis->opcolor->unmappixel=GGIunmappixel;

	return 0;
}

int _GGIdoflush(struct AAhooks *aahook)
{
	static int lock=0;
	
	if (lock++!=0) {lock--;return -EAGAIN;}	/* FXIME use spinlocks here !*/

	aa_renderpalette(aahook->context,aahook->pal, &aa_defrenderparams, 0, 0, 
			aa_scrwidth(aahook->context), aa_scrheight(aahook->context));
	aa_flush(aahook->context);

	lock--;	/* FIXME Spinlocks ... */

	return 0;
}

static struct AAhooks *ahk;
#include "../common/mansync.inc"

#ifdef MANSYNC_CHILD
int GGIflush(ggi_visual *vis)
{
        if (MANSYNC_ISASYNC && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
                if (!mansync_aa_hook_with_a_clashpreventing_name.nrsync) {
                        _mansync_start(vis);
                        DPRINT("_mansync_start() called!\n");
                } else
                        MANSYNC_ISASYNC = 0;
                mansync_aa_hook_with_a_clashpreventing_name.nrsync++;
        } else if (!MANSYNC_ISASYNC && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
                mansync_aa_hook_with_a_clashpreventing_name.nrsync--;
                if (!mansync_aa_hook_with_a_clashpreventing_name.nrsync)
                        _mansync_stop(vis);
                else
                        MANSYNC_ISASYNC = 1;
        }

        return _GGIdoflush(AA_PRIV(vis));
}
#else
int GGIflush(ggi_visual *vis)
{
	if (MANSYNC_ISASYNC && !(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		_mansync_start(vis);

	} else if (!MANSYNC_ISASYNC && (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		_mansync_stop(vis);
	}

	return MANSYNC_ISASYNC;
}
#endif
int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	struct AAhooks *aahook; 
	
	if(GGIcheckmode(vis, tm))
		return -1;

	aahook=LIBGGI_PRIVATE(vis);

	if (!(aahook->isasync))
		_mansync_ignore(vis);

	if (LIBGGI_FB_LINEAR(vis)!=NULL) {
		LIBGGI_FB_LINEAR(vis)=NULL;
		LIBGGI_FB_LINEAR_SIZE(vis)=0;
	}
	
	if (tm->virt.x != GGI_AUTO) aa_defparams.width  = tm->virt.x;
	if (tm->virt.y != GGI_AUTO) aa_defparams.height = tm->virt.y;
	
    	aahook->context=aa_autoinit(&aa_defparams);

	tm->virt.x=aa_imgwidth (aahook->context);
	tm->virt.y=aa_imgheight(aahook->context);
	
	LIBGGI_FB_LINEAR(vis)=aa_image(aahook->context);
	LIBGGI_FB_LINEAR_SIZE(vis)=tm->virt.x*tm->virt.y;
	aa_autoinitkbd(aahook->context,AA_SENDRELEASE);
	aa_autoinitmouse(aahook->context,AA_MOUSEALLMASK);
	
	_GGIdoflush(ahk=aahook);

	if (!(aahook->isasync))
		_mansync_cont(vis);
	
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

	if(	(tm->dpp.x!=1 && tm->dpp.x!=GGI_AUTO) ||
		(tm->dpp.y!=1 && tm->dpp.y!=GGI_AUTO))
		{ err = -1; }
	tm->dpp.x = tm->dpp.y = 1;
	
	if (tm->virt.x == GGI_AUTO) tm->virt.x= 80;	// look at aalib-1.x:aalib.c
	if (tm->virt.y == GGI_AUTO) tm->virt.y= 25; // look at aalib-1.x:aalib.c
	if (tm->visible.x == GGI_AUTO) tm->visible.x= tm->virt.x;
	if (tm->visible.y == GGI_AUTO) tm->visible.y= tm->virt.y;

	/* FIXME: Still doesn't check visible and virt size */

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
