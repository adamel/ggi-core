/* $Id$
***************************************************************************

   Display-SUID

   Copyright (C) 1998 Andreas Beck ??? FIXME   [becka@ggi-project.org]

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

***************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dlfcn.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <sys/mman.h>

#include <ggi/internal/ggi-dl.h>
#include <ggi/internal/internal.h>
//#include "debug.h"

#include <kgi/kgi_commands.h>
#include "suidhook.h"
#include "../Linux_common/vtswitch.inc"


int GGI_suidkgi_kgicommand(ggi_visual *vis,int cmd,void *args)
{
	return graph_ioctl(cmd,args);
}

int GGI_suidkgi_setorigin(ggi_visual *vis,int x,int y)
{
	ggi_coord where;

	int err;

	CHECKXY(vis,x,y);

	where.x=x;
	where.y=y;

	DPRINT("GGIsetorigin:\n");

	if ((err=GGI_suidkgi_kgicommand(vis,CHIP_SETVISFRAME,&where)) != 0) {
		return err;
	}

	vis->origin_x=x;
	vis->origin_y=y;
	
	return 0;
}

#if 0
int GGI_suidkgi_setsplitline(ggi_visual *vis,int y)
{
	if (y<0 || y>LIBGGI_MODE(vis)->visible.y) return -1;

	DPRINT("GGIsetsplitline:\n");
	return GGI_suidkgi_kgicommand(vis,CHIP_SETSPLITLINE,y);
}
#endif

void get_primary_fb(long *sz,long *psz,long *pstart);

/*
 * _Attempt_ to get the default framebuffer.. 
 */
static void _GGIgetmmio(ggi_visual *vis)
{
	suid_hook *shark = SUIDHOOK(vis);

	long regsize,regpsize,regpstart;
	int size=LIBGGI_MODE(vis)->virt.x*LIBGGI_MODE(vis)->virt.y;

	if (LIBGGI_CURWRITE(vis)!=NULL) {
		munmap(LIBGGI_CURWRITE(vis),shark->mmap_length);
		LIBGGI_CURWRITE(vis)=NULL;
		shark->mmap_length=0;
	}

	size=_ggiSetupMode(vis);
	DPRINT("Calculated size=%d bytes\n",size);

	if (size <= 0) 
		return;

	shark->mmap_length=size;	

	/* Now we map the FB ... */
	get_primary_fb(&regsize,&regpsize,&regpstart);
	
	if (regpsize!=regsize)
		DPRINT("Banked framebuffer (%x!=%x) - not implemented !\n",
		       regpsize,regsize);

	if (size>regsize)
		DPRINT("Total framebuffer too small ??? (%x>%x)"
		       "Will probably fail.\n",
		       size,regsize);

	if (size>regpsize) {
		DPRINT("Single bank too small. (%x>%x)"
		       "Cutting down - will probably fail.\n",
		       size,regpsize);
		size=regpsize;
	}
	
	/* FIXME !! */
	LIBGGI_CURWRITE(vis)=mmap(NULL,
                     size,
                     PROT_READ|PROT_WRITE,
                     MAP_SHARED,
                     shark->dev_mem,
	             regpstart);
//	             MMAP_TYPE_MMIO|MMAP_PER_REGION_TYPE|MMAP_FRAMEBUFFER);

	DPRINT("Linear FB=%p\n",LIBGGI_CURWRITE(vis));
	if (LIBGGI_CURWRITE(vis) == (void *)(-1)) {
		LIBGGI_CURWRITE(vis)=NULL;
		shark->mmap_length=0;
	}
}

static int _GGIdomode(ggi_visual *vis)
{
	int err;
	kgi_suggest sug;

	_GGIgetmmio(vis);

	err=(_ggiOpenDL(vis,"generic-stubs","",NULL)==NULL);
	if (err) {
		fprintf(stderr,"display-suidkgi: Can't load the \"generic-stubs\" "
			       "library\n");
	}
		
/*	vis->opdraw->setsplitline=GGI_suidkgi_setsplitline;*/
	vis->opdraw->setorigin=GGI_suidkgi_setorigin;

	sug.id=0;
	do {
		err=GGI_suidkgi_kgicommand(vis,ACCEL_GETSUGGEST,&sug);
		if (err!=0) {
			fprintf(stderr,"display-suidkgi: Failed getting suggestion %d err=%x\n",
				       sug.id,err);
			return -1;	/* Error */
		}

		DPRINT("display-suid - attempting %s (%s)\n",sug.name,sug.args);
		err=(_ggiOpenDL(vis,sug.name,sug.args,NULL)==NULL);
		if (err) {
			fprintf(stderr,"display-suidkgi: Can't find an appropriate "
				       "library for %s (%s)\n",
					sug.name,sug.args);
			/* return err; */
		} else {
			DPRINT("Success in loading %s (%s)\n",sug.name,sug.args);
		}
	} while (sug.id!=0);

	return 0;
}

int GGI_suidkgi_setmode(ggi_visual *vis,ggi_mode *tm)
{ 
	int err;
	suid_hook *shark = SUIDHOOK(vis);

	if (vis==NULL) {
		DPRINT("Visual==NULL\n");
		return -1;
	}
	
	/* Temporary */
	if (LIBGGI_CURWRITE(vis)!=NULL) {	/* Unmap mem - it might be invalid after mode-change */
		munmap(LIBGGI_CURWRITE(vis),shark->mmap_length);
		LIBGGI_CURWRITE(vis)=NULL;
	}
	_ggiZapMode(vis,~GGI_DL_OPDISPLAY);


#if 0	// What the hell was that ?
	/* Setup new VT 
	*/
	shark->vt_fd = vtswitch_open(vis); if (shark->vt_fd < 0) {
		return -1;
	}
#endif

	DPRINT_CORE("DRIVER_SETGRAPHMODE:\n");
	err=GGI_suidkgi_kgicommand(vis,DRIVER_SETGRAPHMODE,tm);
	if (err) {
		DPRINT("%d=GGI_suidkgi_kgicommand(vis,DRIVER_SETGRAPHMODE,%p)\n",err,tm);
		return err;
	}
	memcpy(LIBGGI_MODE(vis),tm,sizeof(kgi_modereq));


	return _GGIdomode(vis);
}

int GGI_suidkgi_checkmode(ggi_visual *vis,ggi_mode *tm)
{
	if (vis==NULL)
		return -1;
	
	DPRINT("DRIVER_TESTMODE:\n");
	return GGI_suidkgi_kgicommand(vis,DRIVER_TESTMODE,tm);
}

int GGI_suidkgi_getmode(ggi_visual *vis,ggi_mode *tm)
{
	DPRINT("In GGIgetmode(%p,%p)\n",vis,tm);
	if (vis==NULL)
		return -1;
	
	DPRINT("DRIVER_GETGRAPHMODE:\n");
	return GGI_suidkgi_kgicommand(vis,DRIVER_GETGRAPHMODE,tm);
}

int GGI_suidkgi_setflags(ggi_visual *vis,ggi_flags flags)
{
	LIBGGI_FLAGS(vis)=flags;
	return 0;
}


void handle_switched_away(ggi_visual *vis)
{
	/* Reset the graphic card into text mode, ready for console
	 * switching.  VT switching remains disabled during this
	 * routine.
	 */

#if 1
	raise(11 /*SIGSEGV*/);
#else
	!!! implement me
#endif
}


void handle_switched_back(ggi_visual *vis)
{
	/* Restore the graphic card to the mode it was in before
	 * switched away.  VT switching remains disabled during this
	 * routine.
	 */

#if 1
	raise(11 /*SIGSEGV*/);
#else
	!!! implement me
#endif
}
