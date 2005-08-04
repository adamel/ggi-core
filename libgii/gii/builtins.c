/* $Id$
******************************************************************************

   Libgii builtin targets binding.

   Copyright (C) 2005 Eric Faurot	[eric.faurot@gmail.com]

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

#include "config.h"
#include <ggi/gg.h>
#include <ggi/internal/gii.h>
#include <string.h>

/* XXX in ggi/gii-input.h */
typedef int (*giifunc_dlinit)(struct gii_input *inp,
			      const char *args, void *argptr,
			      const char *target);

#ifdef BUILTIN_FILTER_MOUSE
giifunc_dlinit filter_mouse;
#endif
#ifdef BUILTIN_FILTER_KEYTRANS
giifunc_dlinit filter_keytrans;
#endif
#ifdef BUILTIN_FILTER_SAVE
giifunc_dlinit filter_save;
#endif
#ifdef BUILTIN_FILTER_TCP
giifunc_dlinit filter_tcp;
#endif


#ifdef BUILTIN_INPUT_NULL
giifunc_dlinit GIIdl_null;
#endif
#ifdef BUILTIN_INPUT_FILE
giifunc_dlinit GIIdl_file;
#endif
#ifdef BUILTIN_INPUT_IPAQ_TS
giifunc_dlinit GIIdl_ipaq_touchscreen;
#endif
#ifdef BUILTIN_INPUT_ZAURUS_TS
giifunc_dlinit GIIdl_zaurus_ts;
#endif
#ifdef BUILTIN_INPUT_TCP
giifunc_dlinit GIIdl_tcp;
#endif
#ifdef BUILTIN_INPUT_STDIN
giifunc_dlinit GIIdl_stdin;
#endif
#ifdef BUILTIN_INPUT_X
giifunc_dlinit GIIdl_x;
#endif
#ifdef BUILTIN_INPUT_XWIN
giifunc_dlinit GIIdl_xwin;
#endif
#ifdef BUILTIN_INPUT_XF86DGA
giifunc_dlinit GIIdl_xf86dga;
#endif
#ifdef BUILTIN_INPUT_MOUSE
giifunc_dlinit GIIdl_mouse;
#endif
#ifdef BUILTIN_INPUT_LINUX_MOUSE
giifunc_dlinit GIIdl_linux_mouse;
#endif
#ifdef BUILTIN_INPUT_LINUX_KBD
giifunc_dlinit GIIdl_linux_kbd;
#endif
#ifdef BUILTIN_INPUT_LINUX_JOY
giifunc_dlinit GIIdl_linux_joy;
#endif
#ifdef BUILTIN_INPUT_LINUX_EVDEV
giifunc_dlinit GIIdl_linux_evdev;
#endif
#ifdef BUILTIN_INPUT_SPACEORB
giifunc_dlinit GIIdl_spaceorb;
#endif
#ifdef BUILTIN_INPUT_VGL
giifunc_dlinit GIIdl_vgl;
#endif
#ifdef BUILTIN_INPUT_DIRECTX
giifunc_dlinit GIIdl_directx;
#endif
#ifdef BUILTIN_INPUT_PCJOY
giifunc_dlinit GIIdl_pcjoy;
#endif
#ifdef BUILTIN_INPUT_LK201
giifunc_dlinit GIIdl_lk201;
#endif
#ifdef BUILTIN_INPUT_KII
giifunc_dlinit GIIdl_kii;
#endif
#ifdef BUILTIN_INPUT_COCOA
giifunc_dlinit GIIdl_cocoa;
#endif
#ifdef BUILTIN_INPUT_QUARTZ
giifunc_dlinit GIIdl_quartz;
#endif


static int GIIdl_builtins(struct gii_input *inp, const char *args, void *argptr,
		     const char *target) {
	/* filters */
#ifdef BUILTIN_FILTER_MOUSE
	if (!strcmp(target, "filter-mouse"))
		return filter_mouse(inp, args, argptr, target);
#endif
#ifdef BUILTIN_FILTER_KEYTRANS
	if (!strcmp(target, "filter-keytrans"))
		return filter_keytrans(inp, args, argptr, target);
	if (!strcmp(target, "filter-key"))
		return filter_keytrans(inp, args, argptr, target);
#endif
#ifdef BUILTIN_FILTER_SAVE
	if (!strcmp(target, "filter-save"))
		return filter_save(inp, args, argptr, target);
#endif
#ifdef BUILTIN_FILTER_TCP
	if (!strcmp(target, "filter-tcp"))
		return filter_tcp(inp, args, argptr, target);
#endif
	/* inputs */
#ifdef BUILTIN_INPUT_NULL
	if (!strcmp(target, "input-null"))
		return GIIdl_null(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_NULL
	if (!strcmp(target, "input-file"))
		return GIIdl_file(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_IPAQ_TS
	if (!strcmp(target, "input-ipaq-ts"))
		return GIIdl_ipaq_ts(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_ZAURUS_TS
	if (!strcmp(target, "input-zaurus-ts"))
		return GIIdl_zaurus_ts(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_TCP
	if (!strcmp(target, "input-tcp"))
		return GIIdl_tcp(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_STDIN
	if (!strcmp(target, "input-stdin"))
		return GIIdl_stdin(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_X
	if (!strcmp(target, "input-x"))
		return GIIdl_x(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_XWIN
	if (!strcmp(target, "input-xwin"))
		return GIIdl_xwin(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_XF86DGA
	if (!strcmp(target, "input-xf86dga"))
		return GIIdl_xf86dga(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_MOUSE
	if (!strcmp(target, "input-mouse"))
		return GIIdl_mouse(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_LINUX_MOUSE
	if (!strcmp(target, "input-linux-mouse"))
		return GIIdl_linux_mouse(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_LINUX_KBD
	if (!strcmp(target, "input-linux-kbd"))
		return GIIdl_linux_kbd(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_LINUX_JOY
	if (!strcmp(target, "input-linux-joy"))
		return GIIdl_linux_joy(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_LINUX_EVDEV
	if (!strcmp(target, "input-linux-evdev"))
		return GIIdl_linux_evdev(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_SPACEORB
	if (!strcmp(target, "input-spaceorb"))
		return GIIdl_spaceorb(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_VGL
	if (!strcmp(target, "input-vgl"))
		return GIIdl_vgl(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_DIRECTX
	if (!strcmp(target, "input-directx"))
		return GIIdl_directx(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_PCJOY
	if (!strcmp(target, "input-pcjoy"))
		return GIIdl_pcjoy(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_LK201
	if (!strcmp(target, "input-lk201"))
		return GIIdl_lk201(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_KII
	if (!strcmp(target, "input-kii"))
		return GIIdl_kii(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_COCOA
	if (!strcmp(target, "input-cocoa"))
		return GIIdl_cocoa(inp, args, argptr, target);
#endif
#ifdef BUILTIN_INPUT_QUARTZ
	if (!strcmp(target, "input-quartz"))
		return GIIdl_quartz(inp, args, argptr, target);
#endif
	return GGI_ENOTFOUND;
}

static void * _builtins_get(void * _, const char *symbol) {
	if(!strcmp(symbol,"GIIdl_builtins"))
		return (void *)GIIdl_builtins;
	return NULL;
}

static gg_scope _builtins;

void _giiInitBuiltins(void);
void _giiExitBuiltins(void);

void _giiInitBuiltins(void)
{
	_builtins = ggNewScope("/builtins", NULL, &_builtins_get,  NULL);
}

void _giiExitBuiltins(void)
{
	ggDelScope(_builtins);
}

