/* $Id$
******************************************************************************

   Display-FBDEV: visual handling

   Copyright (C) 1998 Andrew Apted    [andrew@ggi-project.org]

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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/fbdev.h>
#include <ggi/display/linvtsw.h>


#define FBDEV_OPTIONS  3

static gg_option fbdev_options[FBDEV_OPTIONS] =
{
	{ "noinput", "no" },
	{ "nokbd",   "no" },
	{ "nomouse", "no" }
};


static int GGI_fbdev_flush(ggi_visual *vis, int tryflag)
{
	return 0;
}

static int do_cleanup(ggi_visual *vis)
{
	fbdev_hook *priv = LIBGGI_PRIVATE(vis);

	/* We may be called more than once due to the LibGG cleanup stuff */
	if (priv == NULL) return 0;

	DPRINT("display-fbdev: GGIdlcleanup start.\n");

	if (LIBGGI_FD(vis) >= 0) {

		GGI_fbdev_resetmode(vis);

		if (vis->input != NULL) {
			giiClose(vis->input);
			vis->input = NULL;
		}

		close(LIBGGI_FD(vis));
	}

	if (priv->devicetype) free(priv->devicetype);

	free(priv->normalgc);
	free(priv);

	ggUnregisterCleanup((ggcleanup_func *)do_cleanup, vis);

	DPRINT("display-fbdev: GGIdlcleanup done.\n");

	return 0;
}


int GGIdlinit(ggi_visual *vis, const char *args,void *argptr)
{
	fbdev_hook *priv;
	gii_input *inp;
	int vtnum = -1;

	DPRINT("display-fbdev: GGIdlinit start.\n");

	LIBGGI_PRIVATE(vis) = priv = _ggi_malloc(sizeof(fbdev_hook));
	
	priv->fb_ptr = NULL;
	priv->have_kgi = 0;
		
	if (getenv("GGI_FBDEV_OPTIONS") != 0) {
		if (ggParseOptions(getenv("GGI_FBDEV_OPTIONS"),
			fbdev_options, FBDEV_OPTIONS) == NULL) {
			
			fprintf(stderr, "display-fbdev: error in "
				"$GGI_FBDEV_OPTIONS.\n");
			free(priv);
			return GGI_DL_ERROR;
		}
	}
	
	if (args) {
		args = ggParseOptions((char *)args, fbdev_options,
				FBDEV_OPTIONS);

		if (args == NULL) {
			
			fprintf(stderr, "display-fbdev: error in "
				"arguments.\n");
			free(priv);
			return GGI_DL_ERROR;
		}
	}


	/* handle args */

	while (args && *args && isspace(*args)) args++;

	if (args && *args) {
		priv->devicetype = strdup(args);
	} else if (getenv("FRAMEBUFFER") != NULL) {
		priv->devicetype = strdup(getenv("FRAMEBUFFER"));
	} else {
		priv->devicetype = strdup("/dev/fb0");
	}
	
	priv->inputs = FBDEV_INP_KBD | FBDEV_INP_MOUSE;

	if (toupper(fbdev_options[0].result[0]) != 'N') {
		priv->inputs = 0;
	}
	if (toupper(fbdev_options[1].result[0]) != 'N') {
		priv->inputs &= ~FBDEV_INP_KBD;
	}
	if (toupper(fbdev_options[2].result[0]) != 'N') {
		priv->inputs &= ~FBDEV_INP_MOUSE;
	}
	

	/* now open the framebuffer device */

	LIBGGI_FD(vis) = open(priv->devicetype, O_RDWR);

	if (LIBGGI_FD(vis) < 0) {
		fprintf(stderr, "display-fbdev: Couldn't open "
			"framebuffer device %s: %s\n", priv->devicetype,
			strerror(errno));

		free(priv->devicetype); free(priv);
		return GGI_DL_ERROR;
	}

	/* read original mode on framebuffer */

	if ((ioctl(LIBGGI_FD(vis),FBIOGET_FSCREENINFO,&priv->orig_fix) < 0) ||
	    (ioctl(LIBGGI_FD(vis),FBIOGET_VSCREENINFO,&priv->orig_var) < 0)) {
	    
		perror("display-fbdev: GET_SCREENINFO");

		close(LIBGGI_FD(vis)); LIBGGI_FD(vis) = -1;
		free(priv->devicetype); free(priv);
		return GGI_DL_ERROR;
	}

	LIBGGI_GC(vis) = priv->normalgc = _ggi_malloc(sizeof(ggi_gc));
	
	/* Try to open VT switching helper if possible */
	{
		ggi_linvtsw_arg vtswarg;

		/* Fbcon handles the hw on console switch */
		vtswarg.switchaway = vtswarg.switchback = NULL;
		vtswarg.funcarg = NULL;

		vtswarg.dohalt = 1;
		vtswarg.onconsole = 1;

		if (_ggiAddDL(vis, "helper-linux-vtswitch", NULL, &vtswarg, 0)
		    != NULL) {
			vtnum = vtswarg.vtnum;
		}
	}
	
	/* Open keyboard and mouse input */
	if (priv->inputs & FBDEV_INP_KBD) {
		char strbuf[64];
		char *inputstr = "input-linux-kbd";

		if (vtnum != -1) {
			sprintf(strbuf, "%s:/dev/tty%d", inputstr, vtnum);
			inputstr = strbuf;
		}
		vis->input = giiOpen(inputstr, NULL);

		if (vis->input == NULL) {
			fprintf(stderr, "display-fbdev: Couldn't open kbd.\n");
			close(LIBGGI_FD(vis));
			free(priv->normalgc); free(priv);
			return GGI_DL_ERROR;
		}
	}
	if (priv->inputs & FBDEV_INP_MOUSE) {
		if ((inp = giiOpen("linux-mouse:file", &args, NULL)) != NULL) {
			vis->input = giiJoinInputs(vis->input, inp);
		}
	}

	/* Mode management */
	vis->opdisplay->getmode   = GGI_fbdev_getmode;
	vis->opdisplay->setmode   = GGI_fbdev_setmode;
	vis->opdisplay->checkmode = GGI_fbdev_checkmode;
	vis->opdisplay->getapi    = GGI_fbdev_getapi;
	vis->opdisplay->flush     = GGI_fbdev_flush;
	vis->opdisplay->setflags  = GGI_fbdev_setflags;

	/* Register cleanup handler */
	ggRegisterCleanup((ggcleanup_func *)do_cleanup, vis);

	DPRINT("display-fbdev: GGIdlinit success.\n");

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	return do_cleanup(vis);
}

#include <ggi/internal/ggidlinit.h>
