/* $Id$
***************************************************************************

   LibGG - General Module loading code

   Copyright (C) 1998  MenTaLguY   [mentalg@geocities.com]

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

***************************************************************************
*/

#include <ggi/internal/gg.h>
 
#ifdef __GNUC__
# define alloca __builtin_alloca
#else
# if HAVE_ALLOCA_H
#  include <alloca.h>
# else
#  ifdef _AIX
#pragma alloca
#  else
#   ifndef alloca /* predefined by HP cc +Olibcalls */
char *alloca ();
#   endif
#  endif
# endif
#endif

gg_module ggLoadModule(void *conf, const char *name, const char *version,
                       int flags)
{
	const char *filename;
	filename = _ggMatchConfig(conf, name, version);
	if ( filename != NULL ) {
		if ( flags & GG_MODULE_GLOBAL ) {
			return GGOPENLIB(filename);
		} else {
			return GGOPENLIBGLOBAL(filename);
		}
	} else {
		return GG_NULL_MODULE;
	}
}

void *ggGetSymbolAddress(gg_module module, const char *symbol)
{
#ifdef GG_SYMPREFIX
	char *buffer;
	buffer = alloca(strlen(GG_SYMPREFIX) + strlen(symbol) + 1);
	strcpy(buffer, GG_SYMPREFIX);
	strcat(buffer, symbol);
	return GGGETSYM(module, buffer);
#else
	return GGGETSYM(module, symbol);
#endif
}

void *ggFreeModule(gg_module module)
{
	GGCLOSELIB(module);
}
