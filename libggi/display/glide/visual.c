/* $Id$
***************************************************************************

   GLIDE target - Initialization

   Copyright (C) 1997-1998	Jon Taylor	[taylorj@ecs.csus.edu]
   Copyright (C) 1998		Marcus Sundberg	[marcus@ggi-project.org]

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
#include <string.h>

#include "glidevisual.h"

#if 0
static gg_option glide_options[1] = 
{
	{ "mouse",  "" }
};
#endif

int GGIdlinit(ggi_visual *vis, const char *args,void *argptr)
{
	struct glide_hooks *priv;
	const char *inputname;
	
	DPRINT("GLIDE-lib starting\n");

	if ((priv = malloc(sizeof(struct glide_hooks))) == NULL) {
		return GGI_DL_ERROR;
	}
	if ((LIBGGI_GC(vis) = malloc(sizeof(ggi_gc))) == NULL) {
		free(priv);
		return GGI_DL_ERROR;
	}
	
	if (args != NULL) {
		inputname = args;
	} else {
		if (getenv("DISPLAY") != NULL) {
			inputname = "x";
		} else {
			inputname = "linux-kbd";
		}
	}
	if (strstr(inputname, "linux-kbd") != NULL) {
		priv->on_linux_cons = 1;
	} else {
		priv->on_linux_cons = 0;
	}

	/* Open keyboard input */
	vis->input = giiOpen(inputname, NULL);
	if (vis->input == NULL) {
		fprintf(stderr, "display-glide: Couldn't open input.\n");
		free(LIBGGI_GC(vis));
		free(priv);
		return GGI_DL_ERROR;
	}

#if 0
	/* handle args */

	if (getenv("GGI_GLIDE_OPTIONS") != 0) {
		if (ggParseOptions(getenv("GGI_GLIDE_OPTIONS"),
			glide_options, 1) == NULL) {
			fprintf(stderr, "display-glide: error in "
				"$GGI_GLIDE_OPTIONS.\n");
			free(priv);
			free(LIBGGI_GC(vis));
			return GGI_DL_ERROR;
		}
	}
	
	if (args) {
		if (ggParseOptions((char *)args, glide_options, 1)==NULL) {
			
			fprintf(stderr, "display-glide: error in "
				"arguments.\n");
			free(priv);
			free(LIBGGI_GC(vis));
			return GGI_DL_ERROR;
		}
	}
#endif
	
	/* Prevent 3DFX splash-screen from being displayed */
	if (getenv("FX_GLIDE_NO_SPLASH") == NULL)
		setenv("FX_GLIDE_NO_SPLASH", "1", 0);

	grGlideInit();
	grSstSelect(0);
	
	priv->setmodesuccess = 0;
	LIBGGI_PRIVATE(vis) = priv;

	/* Has mode management */
	vis->opdisplay->flush = GGI_glide_flush;
	vis->opdisplay->getmode = GGI_glide_getmode;
	vis->opdisplay->setmode = GGI_glide_setmode;
	vis->opdisplay->checkmode = GGI_glide_checkmode;
	vis->opdisplay->getapi = GGI_glide_getapi;
	vis->opdisplay->flush = GGI_glide_flush;	

#if 0
	/* Has Event management */
	vis->opdisplay->eventpoll = GGI_glide_eventpoll;
	vis->opdisplay->eventread = GGI_glide_eventread;
	vis->opdisplay->seteventmask = GGIseteventmask;
#endif

	return GGI_DL_OPDISPLAY;
}

int GGIdlcleanup(ggi_visual *vis)
{
	struct glide_hooks *priv = LIBGGI_PRIVATE(vis);

	if (priv->on_linux_cons && priv->setmodesuccess) {
		vtswitch_close(vis);
	}

	giiClose(vis->input);
	vis->input = NULL;

	free(priv);
	free(LIBGGI_GC(vis));
	
	grGlideShutdown();

	return 0;
}

#include <ggi/internal/ggidlinit.h>
