/* $Id$
******************************************************************************

   Display-palemu: initialization

   Copyright (C) 1998 Andrew Apted	[andrew@ggi-project.org]
   Copyright (C) 2000 Marcus Sundberg	[marcus@ggi-project.org]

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

#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include <ggi/internal/ggi-dl.h>
#include <ggi/display/palemu.h>


static const gg_option optlist[] =
{
	{ "parent", "[]" }
};

#define OPT_PARENT	0

#define NUM_OPTS	(sizeof(optlist)/sizeof(gg_option))


static int GGIopen(ggi_visual *vis, struct ggi_dlhandle *dlh,
			const char *args, void *argptr, uint32 *dlret)
{
	PalemuHook *ph;
	gg_option options[NUM_OPTS];
	char target[1024];
	int err;

	/* initialize */
	GGIDPRINT("display-palemu: GGIdlinit start.\n");

	memcpy(options, optlist, sizeof(options));

	LIBGGI_PRIVATE(vis) = ph = _ggi_malloc(sizeof(PalemuHook));

	if ((ph->flush_lock = ggLockCreate()) == NULL) {
		free(ph);
		return GGI_ENOMEM;
	}

	vis->gc = _ggi_malloc(sizeof(ggi_gc));
	ph->opmansync = _ggi_malloc(sizeof(_ggi_opmansync));

	ph->flags  = 0;
	ph->fb_ptr = NULL;


	/* handle arguments */

	if (getenv("GGI_PALEMU_OPTIONS") != NULL) {
		if (ggParseOptions(getenv("GGI_PALEMU_OPTIONS"),
			options, NUM_OPTS) == NULL) {
			
			fprintf(stderr, "display-palemu: error in "
				"$GGI_PALEMU_OPTIONS.\n");
			free(ph);
			return GGI_EARGINVAL;
		}
	}
	
	if (args) {
		args = ggParseOptions((char *) args, options, NUM_OPTS);

		if (args == NULL) {
			fprintf(stderr, "display-palemu: error in "
				"arguments.\n");
			free(ph);
			return GGI_EARGINVAL;
		}
	}

	GGIDPRINT("display-palemu: parent mode is '%s'\n",
		options[OPT_PARENT].result);

	ggiParseMode(options[OPT_PARENT].result, &ph->mode);
	
	/* Setup mansync */
	err = _ggiAddDL(vis, "helper-mansync", NULL, ph->opmansync, 0);
	if (err) {
		fprintf(stderr, "display-palemu: Cannot load "
			"helper-mansync!\n");
		return err;
	}

	MANSYNC_init(vis);


	/* open the parent visual */
	while (args && *args && isspace((unsigned char) *args)) {
		args++;
	}

	GGIDPRINT("display-palemu: opening target: %s\n", args);

	strcpy(target, "");

	if (args) {
		if (ggParseTarget((char *) args, target, 1024) == NULL) {
			/* error occurred */
			free(ph);
			return GGI_EARGINVAL;
		}
	}

	if (*target == 0) {
		strcpy(target, "auto");
	}

	ph->parent = ggiOpen(target, NULL);

	if (ph->parent == NULL) {
		fprintf(stderr, "display-palemu: Failed to open "
			"target: '%s'\n", target);
		free(ph);
		return GGI_ENODEVICE;
	}
	
	ggiSetFlags(ph->parent, GGIFLAG_ASYNC);

	/* add giiInputs, if we have them */

	if (ph->parent->input)
	{
		vis->input=giiJoinInputs(vis->input, ph->parent->input);
		ph->parent->input=NULL;	/* destroy old reference */
	}

	/* Has mode management */
	vis->opdisplay->getmode = GGI_palemu_getmode;
	vis->opdisplay->setmode = GGI_palemu_setmode;
	vis->opdisplay->checkmode = GGI_palemu_checkmode;
	vis->opdisplay->getapi = GGI_palemu_getapi;
	vis->opdisplay->flush = GGI_palemu_flush;
	vis->opdisplay->setflags = GGI_palemu_setflags;

	GGIDPRINT("display-palemu: GGIdlinit succeeded.\n");

	*dlret = GGI_DL_OPDISPLAY;
	return 0;
}

static int GGIclose(ggi_visual *vis, struct ggi_dlhandle *dlh)
{
	PalemuHook *ph = PALEMU_PRIV(vis);

	GGIDPRINT("display-palemu: GGIdlcleanup start.\n");

	if (ph->fb_ptr != NULL) {
		GGI_palemu_resetmode(vis);
	}

	if (ph->parent != NULL) {
		ggiClose(ph->parent);
		ph->parent = NULL;
	}

	LIBGGI_PRIVATE(vis) = NULL;

	ggLockDestroy(ph->flush_lock);

	free(ph->opmansync);
	free(vis->gc);
	free(ph);

	GGIDPRINT("display-palemu: GGIdlcleanup done.\n");

	return 0;
}


static int GGIexit(ggi_visual *vis, struct ggi_dlhandle *dlh)
{
	MANSYNC_deinit(vis);

	return 0;
}


int GGIdl_palemu(int func, void **funcptr)
{
	switch (func) {
	case GGIFUNC_open:
		*funcptr = GGIopen;
		return 0;
	case GGIFUNC_exit:
		*funcptr = GGIexit;
		return 0;
	case GGIFUNC_close:
		*funcptr = GGIclose;
		return 0;
	default:
		*funcptr = NULL;
	}

	return GGI_ENOTFOUND;
}

#include <ggi/internal/ggidlinit.h>
