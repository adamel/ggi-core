/* $Id$
***************************************************************************

   TELE target.

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#include "../common/pixfmt-setup.inc"
#include "../common/gt-auto.inc"

#include "libtele.h"
#include "telehook.h"


int GGIgetapi(ggi_visual *vis, int num, char *apiname, char *arguments)
{
	ggi_graphtype gt = LIBGGI_GT(vis);

	strcpy(arguments,"");


	switch(num) { 
		case 0: strcpy(apiname, "display-tele");
			return 0;

		case 1: strcpy(apiname, "generic-stubs");
			return 0;
			
		case 2: if (GT_SCHEME(gt) == GT_TEXT) {
				return -1;
			}

			strcpy(apiname, "generic-color");
			return 0;
	}

	return -1;
}

int GGIresetmode(ggi_visual *vis)
{
	TeleHook *th = TELE_PRIV(vis);
	TeleEvent ev;

	if (GT_SCHEME(LIBGGI_GT(vis)) == GT_PALETTE) {
		free(vis->palette);
		vis->palette = NULL;
	}

	tclient_new_event(th->client, &ev, TELE_CMD_CLOSE, 0, 0);

	th->mode_up = 0;

	return tclient_write(th->client, &ev);
}

int GGIsetmode(ggi_visual *vis, ggi_mode *mode)
{ 
	TeleHook *th = TELE_PRIV(vis);
	TeleCmdOpenData *w;
	TeleEvent ev;

	char libname[200], libargs[200];

	int id, err;


	/* if window already open, close it */
	
	if (th->mode_up) {
		GGIresetmode(vis);
	}


        if ((err = GGIcheckmode(vis, mode)) != 0) {
		return err;
	}

	memcpy(LIBGGI_MODE(vis), mode, sizeof(ggi_mode));
	
	setup_pixfmt(LIBGGI_PIXFMT(vis), mode->graphtype);


	/* load libraries */

	for (id=1; 0==GGIgetapi(vis, id, libname, libargs); id++) {

		if (_ggiOpenDL(vis, libname, libargs) == NULL) {

			fprintf(stderr,"display-tele: Can't open the "
				"%s (%s) library.\n", libname, libargs);
			return err;
		} else {
			DPRINT("display-tele: Success in loading "
				"%s (%s)\n", libname, libargs);
		}
	}


	/* set up palette */

	if (GT_SCHEME(LIBGGI_GT(vis)) == GT_PALETTE) {
		vis->palette = _ggi_malloc((1 << GT_DEPTH(LIBGGI_GT(vis)))*
					sizeof(ggi_color));
		vis->opcolor->setpalvec = GGIsetpalvec;
	}


	/* override stuff */

	vis->opdraw->putpixel_nc=GGIputpixel_nc;
	vis->opdraw->putpixel=GGIputpixel;
	vis->opdraw->puthline=GGIputhline;
	vis->opdraw->putvline=GGIputvline;
	vis->opdraw->putbox=GGIputbox;

	vis->opdraw->getpixel=GGIgetpixel;
	vis->opdraw->gethline=GGIgethline;
	vis->opdraw->getvline=GGIgetvline;
	vis->opdraw->getbox=GGIgetbox;

	vis->opdraw->drawpixel_nc=GGIdrawpixel_nc;
	vis->opdraw->drawpixel=GGIdrawpixel;
	vis->opdraw->drawhline_nc=GGIdrawhline_nc;
	vis->opdraw->drawhline=GGIdrawhline;
	vis->opdraw->drawvline_nc=GGIdrawvline_nc;
	vis->opdraw->drawvline=GGIdrawvline;
	vis->opdraw->drawbox=GGIdrawbox;
	vis->opdraw->copybox=GGIcopybox;

	vis->opdraw->putc=GGIputc;
/* !!!	vis->opdraw->puts=GGIputs; */
	vis->opdraw->getcharsize=GGIgetcharsize;

	vis->opdraw->setorigin=GGIsetorigin; 


	/* send open window request */

	DPRINT("display-tele: Sending open request...\n");

	w = tclient_new_event(th->client, &ev, TELE_CMD_OPEN,
			      sizeof(TeleCmdOpenData), 0);

	w->graphtype      = (T_Long) mode->graphtype;
	w->frames         = (T_Long) mode->frames;
	w->visible.width  = (T_Long) mode->visible.x;
	w->visible.height = (T_Long) mode->visible.y;
	w->virt.width     = (T_Long) mode->virt.x;
	w->virt.height    = (T_Long) mode->virt.y;
	w->dot.width      = (T_Long) mode->dpp.x;
	w->dot.height     = (T_Long) mode->dpp.y;

	err = tclient_write(th->client, &ev);

	if (err == TELE_ERROR_SHUTDOWN) {
		TELE_HANDLE_SHUTDOWN;
	} else if (err < 0) {
		return err;
	}


	/* receive reply */

	DPRINT("display-tele: Waiting for reply...\n");
	
	tele_receive_reply(vis, &ev, TELE_CMD_OPEN, ev.sequence);


	DPRINT("display-tele: REPLY %d...\n", (int) w->error);

	if (! w->error) {
		th->mode_up = 1;
	}

	mode->graphtype = (uint32) w->graphtype;
	mode->frames    = (uint32) w->frames;
	mode->visible.x = (sint16) w->visible.width;
	mode->visible.y = (sint16) w->visible.height;
	mode->virt.x    = (sint16) w->virt.width;
	mode->virt.y    = (sint16) w->virt.height;
	mode->dpp.x     = (sint16) w->dot.width;
	mode->dpp.y     = (sint16) w->dot.height;

	return w->error;
}

int GGIcheckmode(ggi_visual *vis, ggi_mode *mode)
{
	TeleHook *th = TELE_PRIV(vis);
	TeleCmdOpenData *w;
	TeleEvent ev;

	int err = 0;


	mode->graphtype = _GGIhandle_gtauto(mode->graphtype);

	if (GT_SCHEME(mode->graphtype) & GT_SUB_PACKED_GETPUT) {
		
		mode->graphtype &= ~GT_SUB_PACKED_GETPUT;
		err--;
	}

	if (GT_SIZE(mode->graphtype) != 8) {

		/* !!! FIXME: only 8 bits supported now */

		DPRINT("display-tele: checkmode: Unsupported GT.\n");

		mode->graphtype = GT_8BIT;
		err--;
	}

	if (mode->visible.x > mode->virt.x) {
		mode->virt.x = mode->visible.x;
		err--;
	}

	if (mode->visible.x > mode->virt.x) {
		mode->virt.x = mode->visible.x;
		err--;
	}


	/* pass check onto server */

	DPRINT("display-tele: Sending check request...\n");

	w = tclient_new_event(th->client, &ev, TELE_CMD_CHECK,
			      sizeof(TeleCmdOpenData), 0);

	w->graphtype      = (T_Long) mode->graphtype;
	w->frames         = (T_Long) mode->frames;
	w->visible.width  = (T_Long) mode->visible.x;
	w->visible.height = (T_Long) mode->visible.y;
	w->virt.width     = (T_Long) mode->virt.x;
	w->virt.height    = (T_Long) mode->virt.y;
	w->dot.width      = (T_Long) mode->dpp.x;
	w->dot.height     = (T_Long) mode->dpp.y;

	err = tclient_write(th->client, &ev);

	if (err == TELE_ERROR_SHUTDOWN) {
		TELE_HANDLE_SHUTDOWN;
	} else if (err < 0) {
		return err;
	}

	
	/* get reply */
	
	DPRINT("display-tele: Waiting for reply...\n");

	tele_receive_reply(vis, &ev, TELE_CMD_CHECK, ev.sequence);


	DPRINT("display-tele: REPLY %d...\n", (int) w->error);

	mode->graphtype = (uint32) w->graphtype;
	mode->frames    = (uint32) w->frames;
	mode->visible.x = (sint16) w->visible.width;
	mode->visible.y = (sint16) w->visible.height;
	mode->virt.x    = (sint16) w->virt.width;
	mode->virt.y    = (sint16) w->virt.height;
	mode->dpp.x     = (sint16) w->dot.width;
	mode->dpp.y     = (sint16) w->dot.height;

	return w->error;
}

int GGIgetmode(ggi_visual *vis, ggi_mode *mode)
{
	TeleHook *th = TELE_PRIV(vis);

	if (! th->mode_up) {
		return -1;
	}

	memcpy(mode, LIBGGI_MODE(vis), sizeof(ggi_mode));

	return 0;
}

int GGIsetorigin(ggi_visual *vis, int x, int y)
{
	TeleHook *th = TELE_PRIV(vis);
	TeleCmdSetOriginData *d;
	TeleEvent ev;

        int max_x = LIBGGI_VIRTX(vis) - LIBGGI_X(vis);
        int max_y = LIBGGI_VIRTY(vis) - LIBGGI_Y(vis);

	int err;


	if ((x < 0) || (y < 0) || (x > max_x) || (y > max_y)) {
		DPRINT("display-tele: setorigin out of range:"
			"(%d,%d) > (%d,%d)\n", x, y, max_x, max_y);
		return -1;
	}

	d = tclient_new_event(th->client, &ev, TELE_CMD_SETORIGIN,
			      sizeof(TeleCmdSetOriginData), 0);
	d->x = x;
	d->y = y;

	err = tclient_write(th->client, &ev);

	if (err == TELE_ERROR_SHUTDOWN) {
		TELE_HANDLE_SHUTDOWN;
	}

	vis->origin_x = x;
	vis->origin_y = y;
	
	return err;
}
