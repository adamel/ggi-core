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
#include <string.h>

#include "ggi-dl.h"

static const char *_GGIgetlinearsugstr(ggi_visual *vis,ggi_mode *mode)
{
	switch (mode->graphtype) {
	case GT_TEXT16:
		return "generic-text-16";
	case GT_TEXT32:
		return "generic-text-32";
	case GT_1BIT:
		return "generic-linear-1";
	case GT_4BIT:
		return "generic-linear-4";
	case GT_8BIT:
		return "generic-linear-8";
	case GT_15BIT:
		return "generic-linear-15";
	case GT_16BIT:
		return "generic-linear-16";
	case GT_24BIT:
		return "generic-linear-24";
	case GT_32BIT:
		return "generic-linear-32";
	default:
		return NULL;
	}
	return NULL;
}

/*
 * _Attempt_ to get the default framebuffer.. 
 */
static const char *_GGIgetmmap(ggi_visual *vis,ggi_mode *mode)
{
	const char *cp;
	char *fbaddr;

	_GGIfreedbs(vis);

	cp=_GGIgetlinearsugstr(vis,mode);

	if (cp==NULL) {
		fprintf(stderr,"Unknown bit size used!\n");
		return NULL;
	}

	fbaddr = _ggi_malloc(LIBGGI_FB_SIZE(mode));

	LIBGGI_PIXFMT(vis)->depth = GT_DEPTH(mode->graphtype);
	LIBGGI_PIXFMT(vis)->size = GT_SIZE(mode->graphtype);

	/* !!! FIXME: should set up the masks ! */


	/* Set up directbuffer */
	_ggi_db_add_buffer(LIBGGI_APPLIST(vis), _ggi_db_get_new());
	LIBGGI_APPBUFS(vis)[0]->frame = 0;
	LIBGGI_APPBUFS(vis)[0]->type = GGI_DB_NORMAL | GGI_DB_SIMPLE_PLB;
	LIBGGI_APPBUFS(vis)[0]->read = LIBGGI_APPBUFS(vis)[0]->write = fbaddr;
	LIBGGI_APPBUFS(vis)[0]->layout = blPixelLinearBuffer;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.stride
		= ((GT_SIZE(mode->graphtype) * mode->virt.x)+7) / 8;
	LIBGGI_APPBUFS(vis)[0]->buffer.plb.pixelformat = LIBGGI_PIXFMT(vis);

	/* Set up palette */

	if (GT_SCHEME(LIBGGI_GT(vis)) == GT_PALETTE) {
		vis->palette = _ggi_malloc((1 << GT_DEPTH(LIBGGI_GT(vis)))*
					sizeof(ggi_color));
	}
	
	return cp;
}

int GGIgetapi(ggi_visual *vis,int num, char *apiname ,char *arguments)
{
	switch(num) { 

	case 0: strcpy(apiname, "display-memory");
		strcpy(arguments,"");
		return 0;

	case 1: strcpy(apiname, "generic-stubs");
		strcpy(arguments,"");
		return 0;
		
	case 2: strcpy(apiname, _GGIgetlinearsugstr(vis,LIBGGI_MODE(vis)));
		strcpy(arguments,"");
		return 0;

	case 3: if (GT_SCHEME(LIBGGI_MODE(vis)->graphtype) == GT_TEXT)
			return -1;

		strcpy(apiname, "generic-color");
		strcpy(arguments,"");
		return 0;
	}

	return -1;
}

static int _GGIdomode(ggi_visual *vis,ggi_mode *mode)
{
	int err;
	ggi_suggest sug;
	const char *name;

	DPRINT("display-memory:GGIdo: called\n");

	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);

	DPRINT("display-memory:GGIdo: zap\n");

	name=_GGIgetmmap(vis,mode);
	if (name==NULL)
		return -1;

	DPRINT("display-memory:GGIdo: got mmap\n");

	for(sug.id=1;0==GGIgetapi(vis,sug.id,sug.name,sug.args);sug.id++) {

		err=(_ggiOpenDL(vis,sug.name,sug.args)==NULL);
		if (err) {
			fprintf(stderr,"display-memory: Can't open the %s (%s) library.\n",
				sug.name,sug.args);
			/* In our special case, fail is always fatal. */
			return err;
		} else {
			DPRINT("Success in loading %s (%s)\n",sug.name,sug.args);
		}

	}

	return 0;
}

int GGIsetmode(ggi_visual *vis,ggi_mode *tm)
{ 
	int err;

	DPRINT("display-memory:GGIsetmode: called\n");

	if (vis==NULL) {
		DPRINT("Visual==NULL\n");
		return -1;
	}
	
	DPRINT("display-memory:GGIsetmode: called non NULL\n");
	/* some elements of the mode setup rely on this. */
	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));
	err=_GGIdomode(vis,tm);
	DPRINT("display-memory:GGIsetmode: domode=%d\n",err);

	if (err)
		return err;

	DPRINT("display-memory:GGIsetmode: still here.\n",err);
	memcpy(LIBGGI_MODE(vis),tm,sizeof(ggi_mode));
	ggiIndicateChange(vis,GGI_CHG_APILIST);
	DPRINT("display-memory:GGIsetmode: change indicated\n",err);

	return 0;
}

/**********************************/
/* check any mode (text/graphics) */
/**********************************/
int GGIcheckmode(ggi_visual *vis,ggi_mode *tm)
{
	if (vis==NULL)
		return -1;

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
	
	if (LIBGGI_MODE(vis)==NULL)
		return -1;

	memcpy(tm,LIBGGI_MODE(vis),sizeof(ggi_mode));

	return 0;
}

/*************************/
/* set the current flags */
/*************************/
int GGIsetflags(ggi_visual *vis,ggi_flags flags)
{
	LIBGGI_FLAGS(vis)=flags;
	return 0;
}
   
