/* $Id$
***************************************************************************

   Display-SUID: initialization

   Copyright (C) 1995,1998 Andreas Beck   [becka@ggi-project.org]
   Copyright (C) 1997 Jason McMullan      [jmcc@ggi-project.org]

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
#include <fcntl.h>
#include <sys/mman.h>
#include <signal.h>

#include <kgi/kgi_commands.h>
#include <ggi/internal/ggi-dl.h>
//#include "debug.h"

#include "suidhook.h"

int _suidtarget_dev_mem=-1;

extern struct kgi_device  mydevice;

static ggi_visual *_vis;  /* unix signal handlers suck ass */

static void get_killed(int signum)
{
	fprintf(stderr, "SIGNAL %d OCCURRED\n", signum);
	if (_vis) {
		GGIdlcleanup(_vis);
		_vis = NULL;
	}
	raise(9);
	raise(signum);
}

int GGI_suidkgi_flush(ggi_visual *vis,int tryflag)
{
	/* Mainly here to stop those annoying '_default_error' messages
	 * in the debugging output.
	 */
	return 0;
}

extern ggi_uint law_base;

int GGIdlinit(ggi_visual *vis,const char *args,void *argptr)
{
	int x,y;
	ggi_mode mode;
	void *memptr=NULL;
  	suid_hook *shark;

	shark = LIBGGI_PRIVATE(vis) = _ggi_malloc(sizeof(suid_hook));
  	
	LIBGGI_FD(vis)=LIBGGI_SELECT_FD(vis)=-1; /* There are no FDs for suidKGI. */
	LIBGGI_GC(vis) = _ggi_malloc(sizeof(ggi_gc));

	shark->is_up=0;
	shark->dev_mem=_suidtarget_dev_mem=-1;
	shark->mmap_length=0;

	/* Open GII for input */
	vis->input = giiOpen("input-linux-kbd", NULL);
	if (vis->input == NULL) {
		fprintf(stderr, "display-suidkgi: Couldn't open kbd.\n");
/*		close(LIBGGI_FD(vis));
		free(shark);
		return GGI_DL_ERROR;		PUT ME BACK IN ! TESTING ! */
	}

	/* Has mode management */
	vis->opdisplay->getmode=GGI_suidkgi_getmode;
	vis->opdisplay->setmode=GGI_suidkgi_setmode;
	vis->opdisplay->checkmode=GGI_suidkgi_checkmode;
	vis->opdisplay->flush=GGI_suidkgi_flush;
	vis->opdisplay->kgicommand=GGI_suidkgi_kgicommand;
	vis->opdisplay->setflags=GGI_suidkgi_setflags;
	vis->opdraw->setorigin=GGI_suidkgi_setorigin;

	vis->w_frame=malloc(sizeof(ggi_directbuffer)); // FIXME !
	vis->r_frame=malloc(sizeof(ggi_directbuffer)); // FIXME !
	LIBGGI_CURWRITE(vis)=NULL;
	LIBGGI_CURREAD(vis)=NULL;

	if (iopl(3)) {perror("iopl");exit(2); }
	DPRINT("IOPL is here.\n");
  
	if (-1 == (shark->dev_mem = _suidtarget_dev_mem = open("/dev/mem",O_RDWR))) { perror("opening /dev/mem");exit(3); }
	memptr=mmap(NULL,64*1024,PROT_READ|PROT_WRITE,MAP_SHARED,shark->dev_mem,0xa0000);
	DPRINT("Have mmap at %p.\n",memptr);

	law_base=0xf3000000;
	if (suidkgi_init_module()) {DPRINT("Init has failed. Tough luck.\n");exit(1); }

	DPRINT("Init was o.k.\n");
	signal(SIGSEGV,get_killed);
	signal(SIGINT,get_killed);
	signal(SIGTERM,get_killed);
	shark->is_up=1;

#if 1
	/* Not sure, if this is needed, but ... */
	mode.frames=1;
	mode.graphtype=GT_TEXT16;
	mode.visible.x=mode.virt.x=80;
	mode.visible.y=mode.virt.y=25;
	mode.dpp.x = 8;mode.dpp.y =16;
	x=GGI_suidkgi_checkmode(vis,&mode);
	DPRINT("TESTMODE1 says %d.\n",x);
	x=GGI_suidkgi_setmode(vis,&mode);
	DPRINT("SETMODE1 says %d.\n",x);
#endif

#undef TESTING_THE_SUID_TARGET
#ifdef TESTING_THE_SUID_TARGET

	#ifdef GoneByeBye
	for(x=0;x<480;x++)
	{
		GGI_suidkgi_setsplitline(vis, x);
		_ggi_usleep(100000);
	}
	#endif

	mode.frames=1;
	mode.graphtype=GT_8BIT;
	mode.visible.x=mode.virt.x=320;
	mode.visible.y=mode.virt.y=200;
	mode.dpp.x    =mode.dpp.y =1;
	x=ggiCheckMode(vis,&mode);
	DPRINT("TESTMODE3 says %d.\n",x);
	x=ggiSetMode(vis,&mode);
	DPRINT("SETMODE3 says %d.\n",x);

	sleep(1);

	for(y=0;y<200;y++)
	{ 
		for(x=0;x<320;x++)
		{ 
			*((unsigned char *)memptr+x+y*320)=x+y; 
		}
		usleep(1);
	}
	sleep(1);

	mode.frames=1;
	mode.graphtype=GT_TEXT16;
	mode.visible.x=mode.virt.x=80;
	mode.visible.y=mode.virt.y=25;
	mode.dpp.x = 8;mode.dpp.y =16;
	x=GGI_suidkgi_checkmode(vis,&mode);
	DPRINT("TESTMODE4 says %d.\n",x);
	x=GGI_suidkgi_setmode(vis,&mode);
	DPRINT("SETMODE4 says %d.\n",x);

	sleep(1);

	suidkgi_cleanup_module();

	DPRINT("Cleanup went well.\n");
	close(shark->dev_mem);
	exit(1);
#endif

	return GGI_DL_OPDISPLAY|GGI_DL_OPDRAW;
}

int GGIdlcleanup(ggi_visual *vis)
{
  	suid_hook *shark = SUIDHOOK(vis);
	
	if (! shark) {
		return -1;
	}

	if (shark->is_up) {
		suidkgi_cleanup_module();

		if (shark->vt_fd >= 0) {
			vtswitch_close(vis);
			shark->vt_fd = -1;
		}

		DPRINT("Cleanup went well.\n");
		close(shark->dev_mem);
		shark->is_up=0;
	}

	if (vis->input) {
		giiClose(vis->input);
		vis->input = NULL;
	}
	
	free(shark);

	return 0;
}
		
#include <ggi/internal/ggidlinit.h>
