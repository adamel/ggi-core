/*
******************************************************************************

   LibGAlloc implementation for KGI Radeon target -- Initialization.

   Copyright (c) Thu Dec 12 23:48:08 EST 2002 by: 
	Brian S. Julin		bri@calyx.com
   
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   The above copyright notice applies to all files in this package, unless 
   explicitly stated otherwise in the file itself or in a file named COPYING 
   in the same directory as the file.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.


******************************************************************************
*/

#include "kgi_Radeon_galloc.h"

/* Yeah, I know, this sucks and we need to get these strings packed inside
   a function or something.
*/

static char *rtstrings[GA_RTNUM] = {GA_RTSTRINGS};
static char *rtunsetstrings[1] = { "no subtype" };
static char *rtframestrings[GA_RTFRAMENUM]	= {GA_RTFRAMESTRINGS};
static char *rtbufferstrings[GA_RTBUFFERNUM]	= {GA_RTBUFFERSTRINGS};
static char *rtbobstrings[GA_RTBOBNUM]		= {GA_RTBOBSTRINGS};
static char *rtspritestrings[GA_RTSPRITENUM]	= {GA_RTSPRITESTRINGS};
static char *rtvideostrings[GA_RTVIDEONUM]	= {GA_RTVIDEOSTRINGS};
static char *rtwindowstrings[GA_RTWINDOWNUM]	= {GA_RTWINDOWSTRINGS};
static char *rtmiscstrings[GA_RTMISCNUM]	= {GA_RTMISCSTRINGS};
static char *rtrendererstrings[GA_RTRENDERERNUM] = {GA_RTRENDERERSTRINGS};
static char *rtresliststrings[GA_RTRESLISTNUM]	= {GA_RTRESLISTSTRINGS};

static int GGIopen(ggi_visual *vis, struct ggi_dlhandle *dlh,
		   const char *args, void *argptr, uint32 *dlret)
{
	gallocpriv *priv;
	GALLOCDPRINT_LIBS("GGIopen(%p, %p, %s, %p, %p)"
			  " called for Kgi_Radeon_GAlloc sublib\n",
			  vis, dlh, args ? args : "(NULL)", argptr, dlret);

	priv = LIBGGI_GALLOCEXT(vis);

	/*-* Initialize target-private data structure */

	/*-* Hook in target functions */

	if (priv->set == priv->dummy)
		priv->set = GALLOC_Kgi_Radeon_Set;

	if (priv->release == priv->dummy)
		priv->release = GALLOC_Kgi_Radeon_Release;

	if (priv->checkifshareable == priv->dummy)
		priv->checkifshareable = GALLOC_Kgi_Radeon_CheckIfShareable;

	if (priv->anprintf == priv->dummy)
		priv->anprintf = GALLOC_Kgi_Radeon_anprintf;

	if (priv->check == priv->dummy)
		priv->check = GALLOC_Kgi_Radeon_Check;

	if (priv->_mode == priv->dummy)
		priv->_mode = GALLOC_Kgi_Radeon__Mode;

        /*-* Apply initial values */
	if (priv->haslist == priv->dummy)
		priv->haslist = kgi_Radeon_haslist;

	priv->rtstrings = rtstrings;
	priv->rtsubstrings = malloc(GA_RTNUM * sizeof(char **));
	priv->rtsubstrings[0] = rtunsetstrings;
	priv->rtsubstrings[1] = rtframestrings;
	priv->rtsubstrings[2] = rtbufferstrings;
	priv->rtsubstrings[3] = rtbobstrings;
	priv->rtsubstrings[4] = rtspritestrings;
	priv->rtsubstrings[5] = rtvideostrings;
	priv->rtsubstrings[6] = rtwindowstrings;
	priv->rtsubstrings[7] = rtmiscstrings;
	priv->rtsubstrings[8] = rtrendererstrings;
	priv->rtsubstrings[9] = rtresliststrings;

	if (priv->default_callbacks[0] == priv->dummy)
		priv->default_callbacks[0] = ggiGA_default_match;
	if (priv->default_callbacks[1] == priv->dummy)
		priv->default_callbacks[1] = ggiGA_default_precheck;
	if (priv->default_callbacks[2] == priv->dummy)
		priv->default_callbacks[2] = ggiGA_default_check;
	if (priv->default_callbacks[3] == priv->dummy)
		priv->default_callbacks[3] = ggiGA_default_check;
	if (priv->default_callbacks[4] == priv->dummy)
		priv->default_callbacks[4] = ggiGA_default_uncheck;
	if (priv->default_callbacks[5] == priv->dummy)
		priv->default_callbacks[5] = ggiGA_default_check;
	if (priv->default_callbacks[6] == priv->dummy)
		priv->default_callbacks[6] = ggiGA_default_set;
	if (priv->default_callbacks[7] == priv->dummy)
		priv->default_callbacks[7] = ggiGA_default_unset;
	if (priv->default_callbacks[8] == priv->dummy)
		priv->default_callbacks[8] = ggiGA_default_release;

	*dlret = GGI_DL_EXTENSION;
	return 0;
}	/* GGIopen */


static int GGIclose(ggi_visual *vis, struct ggi_dlhandle *dlh)
{
	GALLOCDPRINT_LIBS("GGIdlclose(%p, %p) called for Kgi_Radeon_GAlloc sublib\n",
			  vis, dlh);

	/*-* Free target-private structure */


	return 0;
}	/* GGIclose */


int GALLOCdl_kgi_Radeon_galloc(int func, void **funcptr)
{
	switch (func) {
	case GGIFUNC_open:
		*funcptr = GGIopen;
		return 0;
	case GGIFUNC_exit:
		*funcptr = NULL;
		return 0;
	case GGIFUNC_close:
		*funcptr = GGIclose;
		return 0;
	default:
		*funcptr = NULL;
	}	/* switch */
      
	return GGI_ENOTFOUND;
}	/* GALLOCdl_kgi_Radeon_galloc */

/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
