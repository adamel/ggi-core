/* $Id$
***************************************************************************
  
   LibGG - API header file
  
   1998 Marcus Sundberg		[marcus@ggi-project.org]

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

#ifndef _GGI_INTERNAL_GG_H
#define _GGI_INTERNAL_GG_H

#include <ggi/gg.h>
#include <ggi/errors.h>
#include <string.h>
 
#ifdef _WIN32
#include <windows.h> 
#define GGOPENLIB(filename)	LoadLibrary((filename))
#define GGOPENLIBGLOBAL(filename) GGOPENLIB(filename)
#define GGGETSYM(handle,sym)	GetProcAddress((handle),(sym))
#define GGCLOSELIB(handle)	FreeLibrary((handle))
#else /* _WIN32 */
#include <dlfcn.h>
#ifdef RTLD_LAZY
#define GGOPENLIB(filename)		dlopen((filename), RTLD_LAZY)
#ifdef RTLD_GLOBAL
#define GGOPENLIBGLOBAL(filename)	dlopen((filename), RTLD_LAZY | RTLD_GLOBAL)
#else
#define GGOPENLIBGLOBAL(filename)	dlopen((filename), RTLD_LAZY)
#endif /* RTLD_GLOBAL */
#elif defined(DL_LAZY)
#define GGOPENLIB(filename)		dlopen((filename), DL_LAZY)
#define GGOPENLIBGLOBAL(filename)	dlopen((filename), DL_LAZY)
#else
#error This system has an unknown dlopen() call !!!
#endif /* RTLD_LAZY */
#define GGGETSYM(handle,sym)	dlsym((handle),(sym))
#define GGCLOSELIB(handle)	dlclose((handle))
#endif /* _WIN32 */

#if defined(__OpenBSD__) || defined(__DJGPP__) /* a.out or non-Win32 COFF systems */
#define GG_SYMPREFIX		"_"
#endif

const char *_ggMatchConfig(void *conf, const char *name, const char *version);

#endif /* _GGI_INTERNAL_GG_H */

