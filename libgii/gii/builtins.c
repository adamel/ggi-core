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
#include <ggi/gii-module.h>
#include <ggi/internal/gii_debug.h>
#include <string.h>


#ifdef BUILTIN_FILTER_KEYTRANS
extern struct gii_module GIIdl_filter_keytrans;
#endif
#ifdef BUILTIN_FILTER_MOUSE
extern struct gii_module GIIdl_filter_mouse;
#endif
#ifdef BUILTIN_FILTER_TCP
extern struct gii_module GIIdl_filter_tcp;
#endif
#ifdef BUILTIN_FILTER_SAVE
extern struct gii_module GIIdl_filter_save;
#endif
#ifdef BUILTIN_INPUT_AA
extern struct gii_module GIIdl_aa;
#endif
#ifdef BUILTIN_INPUT_COCOA
extern struct gii_module GIIdl_cocoa;
#endif
#ifdef BUILTIN_INPUT_DIRECTX
extern struct gii_module GIIdl_directx;
#endif
#ifdef BUILTIN_INPUT_FDSELECT
extern struct gii_module GIIdl_fdselect;
#endif
#ifdef BUILTIN_INPUT_FILE
extern struct gii_module GIIdl_file;
#endif
#ifdef BUILTIN_INPUT_IPAQ_TS
extern struct gii_module GIIdl_ipaq;
#endif
#ifdef BUILTIN_INPUT_KII
extern struct gii_module GIIdl_kii;
#endif
#ifdef BUILTIN_INPUT_LINUX_EVDEV
extern struct gii_module GIIdl_linux_evdev;
#endif
#ifdef BUILTIN_INPUT_LINUX_KBD
extern struct gii_module GIIdl_linux_kbd;
#endif
#ifdef BUILTIN_INPUT_LINUX_JOY
extern struct gii_module GIIdl_linux_joy;
#endif
#ifdef BUILTIN_INPUT_LINUX_MOUSE
extern struct gii_module GIIdl_linux_mouse;
#endif
#ifdef BUILTIN_INPUT_LK201
extern struct gii_module GIIdl_lk201;
#endif
#ifdef BUILTIN_INPUT_MEMORY
extern struct gii_module GIIdl_memory;
#endif
#ifdef BUILTIN_INPUT_MOUSE
extern struct gii_module GIIdl_mouse;
#endif
#ifdef BUILTIN_INPUT_NULL
extern struct gii_module GIIdl_null;
#endif
#ifdef BUILTIN_INPUT_PCJOY
extern struct gii_module GIIdl_pcjoy;
#endif
#ifdef BUILTIN_INPUT_QUARTZ
extern struct gii_module GIIdl_quartz;
#endif
#ifdef BUILTIN_INPUT_SPACEORB
extern struct gii_module GIIdl_spaceorb;
#endif
#ifdef BUILTIN_INPUT_STDIN
extern struct gii_module GIIdl_stdin;
#endif
#ifdef BUILTIN_INPUT_TCP
extern struct gii_module GIIdl_tcp;
#endif
#ifdef BUILTIN_INPUT_TELE
extern struct gii_module GIIdl_tele;
#endif
#ifdef BUILTIN_INPUT_TERMINFO
extern struct gii_module GIIdl_terminfo;
#endif
#ifdef BUILTIN_INPUT_VGL
extern struct gii_module GIIdl_vgl;
#endif
#ifdef BUILTIN_INPUT_VNC
extern struct gii_module GIIdl_vnc;
#endif
#ifdef BUILTIN_INPUT_X
extern struct gii_module GIIdl_x;
extern struct gii_module GIIdl_xwin;
#ifdef HAVE_XF86DGA
extern struct gii_module GIIdl_xf86dga;
#endif
#endif
#ifdef BUILTIN_INPUT_ZAURUS_TS
extern struct gii_module GIIdl_zaurus;
#endif


static struct gii_module *gii_modules[] = {
#ifdef BUILTIN_FILTER_KEYTRANS
	&GIIdl_filter_keytrans,
#endif
#ifdef BUILTIN_FILTER_MOUSE
	&GIIdl_filter_mouse,
#endif
#ifdef BUILTIN_FILTER_SAVE
	&GIIdl_filter_save,
#endif
#ifdef BUILTIN_FILTER_TCP
	&GIIdl_filter_tcp,
#endif
#ifdef BUILTIN_INPUT_AA
	&GIIdl_aa,
#endif
#ifdef BUILTIN_INPUT_COCOA
	&GIIdl_cocoa,
#endif
#ifdef BUILTIN_INPUT_DIRECTX
	&GIIdl_directx,
#endif
#ifdef BUILTIN_INPUT_FDSELECT
	&GIIdl_fdselect,
#endif
#ifdef BUILTIN_INPUT_FILE
	&GIIdl_file,
#endif
#ifdef BUILTIN_INPUT_IPAQ_TS
	&GIIdl_ipaq,
#endif
#ifdef BUILTIN_INPUT_KII
	&GIIdl_kii,
#endif
#ifdef BUILTIN_INPUT_LK201
	&GIIdl_lk201,
#endif
#ifdef BUILTIN_INPUT_LINUX_EVDEV
	&GIIdl_linux_evdev,
#endif
#ifdef BUILTIN_INPUT_LINUX_JOY
	&GIIdl_linux_joy,
#endif
#ifdef BUILTIN_INPUT_LINUX_KBD
	&GIIdl_linux_kbd,
#endif
#ifdef BUILTIN_INPUT_LINUX_MOUSE
	&GIIdl_linux_mouse,
#endif
#ifdef BUILTIN_INPUT_MEMORY
	&GIIdl_memory,
#endif
#ifdef BUILTIN_INPUT_MOUSE
	&GIIdl_mouse,
#endif
#ifdef BUILTIN_INPUT_NULL
	&GIIdl_null,
#endif
#ifdef BUILTIN_INPUT_PCJOY
	&GIIdl_pcjoy,
#endif
#ifdef BUILTIN_INPUT_QUARTZ
	&GIIdl_quartz,
#endif
#ifdef BUILTIN_INPUT_SPACEORB
	&GIIdl_spaceorb,
#endif
#ifdef BUILTIN_INPUT_STDIN
	&GIIdl_stdin,
#endif
#ifdef BUILTIN_INPUT_TCP
	&GIIdl_tcp,
#endif
#ifdef BUILTIN_INPUT_TERMINFO
	&GIIdl_terminfo,
#endif
#ifdef BUILTIN_INPUT_VGL
	&GIIdl_vgl,
#endif
#ifdef BUILTIN_INPUT_VNC
	&GIIdl_vnc,
#endif
#ifdef BUILTIN_INPUT_X
        &GIIdl_x,
	&GIIdl_xwin,
#ifdef HAVE_XF86DGA
	&GIIdl_xf86dga,
#endif
#endif
#ifdef BUILTIN_INPUT_ZAURUS_TS
	&GIIdl_zaurus,
#endif
	NULL
};

static void * _builtins_get(void * _, const char *symbol) {
	if(!strcmp(symbol, GII_DLINIT_SYM))
		return (void *)gii_modules;
	DPRINT_LIBS("! builtin symbol '%s' not found\n",symbol);
	return NULL;
}

static struct gg_scope *_builtins;

void _giiInitBuiltins(void);
void _giiExitBuiltins(void);

void _giiInitBuiltins(void)
{
	_builtins = ggNewScope("@libgii", NULL, &_builtins_get,  NULL);
}

void _giiExitBuiltins(void)
{
	ggDelScope(_builtins);
}

#ifndef HAVE_CONFFILE
char const *_giibuiltinconf[] = {
#include "builtins.inc"
	NULL
};
#endif /* HAVE_CONFFILE */
