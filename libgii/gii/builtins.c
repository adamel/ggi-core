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


#include "gii-internal.h"

#include <ggi/gii-module.h>
#include <ggi/gii.h>

#include <ggi/gg.h>
#include <ggi/gg-api.h>
#include <ggi/internal/gii_debug.h>

#include <string.h>


#ifdef BUILTIN_FILTER_MOUSE
giifunc_src_init filter_mouse;
#endif
#ifdef BUILTIN_FILTER_KEYTRANS
giifunc_src_init filter_keytrans;
#endif
#ifdef BUILTIN_FILTER_SAVE
giifunc_src_init filter_save;
#endif
#ifdef BUILTIN_FILTER_TCP
giifunc_src_init filter_tcp;
#endif


#ifdef BUILTIN_INPUT_NULL
giifunc_src_init input_null;
#endif
#ifdef BUILTIN_INPUT_FILE
giifunc_src_init input_file;
#endif
#ifdef BUILTIN_INPUT_IPAQ_TS
giifunc_src_init input_ipaq_ts;
#endif
#ifdef BUILTIN_INPUT_ZAURUS_TS
giifunc_src_init input_zaurus_ts;
#endif
#ifdef BUILTIN_INPUT_TCP
giifunc_src_init input_tcp;
#endif
#ifdef BUILTIN_INPUT_STDIN
giifunc_src_init input_stdin;
#endif
#ifdef BUILTIN_INPUT_X
giifunc_src_init input_x;
#endif
#ifdef BUILTIN_INPUT_XWIN
giifunc_src_init input_xwin;
#endif
#ifdef BUILTIN_INPUT_XF86DGA
giifunc_src_init input_xf86dga;
#endif
#ifdef BUILTIN_INPUT_MOUSE
giifunc_src_init input_mouse;
#endif
#ifdef BUILTIN_INPUT_LINUX_MOUSE
giifunc_src_init input_linux_mouse;
#endif
#ifdef BUILTIN_INPUT_LINUX_KBD
giifunc_src_init input_linux_kbd;
#endif
#ifdef BUILTIN_INPUT_LINUX_JOY
giifunc_src_init input_linux_joy;
#endif
#ifdef BUILTIN_INPUT_LINUX_EVDEV
giifunc_src_init input_linux_evdev;
#endif
#ifdef BUILTIN_INPUT_SPACEORB
giifunc_src_init input_spaceorb;
#endif
#ifdef BUILTIN_INPUT_VGL
giifunc_src_init input_vgl;
#endif
#ifdef BUILTIN_INPUT_DIRECTX
giifunc_src_init input_directx;
#endif
#ifdef BUILTIN_INPUT_PCJOY
giifunc_src_init input_pcjoy;
#endif
#ifdef BUILTIN_INPUT_LK201
giifunc_src_init input_lk201;
#endif
#ifdef BUILTIN_INPUT_KII
giifunc_src_init input_kii;
#endif
#ifdef BUILTIN_INPUT_COCOA
giifunc_src_init input_cocoa;
#endif
#ifdef BUILTIN_INPUT_QUARTZ
giifunc_src_init input_quartz;
#endif


static int GIIdlinit(struct gii_source *src, const char *target,
		     const char *args, void *argptr) {
	/* filters */
#ifdef BUILTIN_FILTER_MOUSE
	if (!strcmp(target, "filter-mouse"))
		return filter_mouse(src, target, args, argptr);
#endif
#ifdef BUILTIN_FILTER_KEYTRANS
	if (!strcmp(target, "filter-keytrans"))
		return filter_keytrans(src, target, args, argptr);
	if (!strcmp(target, "filter-key"))
		return filter_keytrans(src, target, args, argptr);
#endif
#ifdef BUILTIN_FILTER_SAVE
	if (!strcmp(target, "filter-save"))
		return filter_save(src, target, args, argptr);
#endif
#ifdef BUILTIN_FILTER_TCP
	if (!strcmp(target, "filter-tcp"))
		return filter_tcp(src, target, args, argptr);
#endif
	/* inputs */
#ifdef BUILTIN_INPUT_NULL
	if (!strcmp(target, "input-null"))
		return input_null(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_FILE
	if (!strcmp(target, "input-file"))
		return input_file(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_IPAQ_TS
	if (!strcmp(target, "input-ipaq-ts"))
		return input_ipaq_ts(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_ZAURUS_TS
	if (!strcmp(target, "input-zaurus-ts"))
		return input_zaurus_ts(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_TCP
	if (!strcmp(target, "input-tcp"))
		return input_tcp(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_STDIN
	if (!strcmp(target, "input-stdin"))
		return input_stdin(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_X
	if (!strcmp(target, "input-x"))
		return input_x(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_XWIN
	if (!strcmp(target, "input-xwin"))
		return input_xwin(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_XF86DGA
	if (!strcmp(target, "input-xf86dga"))
		return input_xf86dga(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_MOUSE
	if (!strcmp(target, "input-mouse"))
		return input_mouse(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_LINUX_MOUSE
	if (!strcmp(target, "input-linux-mouse"))
		return input_linux_mouse(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_LINUX_KBD
	if (!strcmp(target, "input-linux-kbd"))
		return input_linux_kbd(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_LINUX_JOY
	if (!strcmp(target, "input-linux-joy"))
		return input_linux_joy(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_LINUX_EVDEV
	if (!strcmp(target, "input-linux-evdev"))
		return input_linux_evdev(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_SPACEORB
	if (!strcmp(target, "input-spaceorb"))
		return input_spaceorb(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_VGL
	if (!strcmp(target, "input-vgl"))
		return input_vgl(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_DIRECTX
	if (!strcmp(target, "input-directx"))
		return input_directx(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_PCJOY
	if (!strcmp(target, "input-pcjoy"))
		return input_pcjoy(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_LK201
	if (!strcmp(target, "input-lk201"))
		return input_lk201(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_KII
	if (!strcmp(target, "input-kii"))
		return input_kii(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_COCOA
	if (!strcmp(target, "input-cocoa"))
		return input_cocoa(src, target, args, argptr);
#endif
#ifdef BUILTIN_INPUT_QUARTZ
	if (!strcmp(target, "input-quartz"))
		return input_quartz(src, target, args, argptr);
#endif
	return GGI_ENOTFOUND;
}

static void * _builtins_get(void * _, const char *symbol) {
	if(!strcmp(symbol,"GIIdlinit"))
		return (void *)GIIdlinit;
	return NULL;
}

static gg_scope _builtins;

void _giiInitBuiltins(void)
{
	_builtins = ggNewScope("/@gii", NULL, &_builtins_get,  NULL);
}

void _giiExitBuiltins(void)
{
	ggDelScope(_builtins);
}

