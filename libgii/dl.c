/* $Id$
******************************************************************************

   Input library for GGI. Library extensions dynamic loading.

   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]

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

#ifdef _WIN32
#include <windows.h> 
#define GIIOPENLIB(filename)	LoadLibrary((filename))
#define GIIOPENLIBGLOBAL(filename) GIIOPENLIB(filename)
#define GIIGETSYM(handle,sym)	GetProcAddress((handle),(sym))
#define GIICLOSELIB(handle)	FreeLibrary((handle))
#else /* _WIN32 */

#include <dlfcn.h>
#ifdef RTLD_LAZY
#define GIIOPENLIB(filename)		dlopen((filename), RTLD_LAZY)
#ifdef RTLD_GLOBAL
#define GIIOPENLIBGLOBAL(filename)	dlopen((filename), RTLD_LAZY | RTLD_GLOBAL)
#else
#define GIIOPENLIBGLOBAL(filename)	dlopen((filename), RTLD_LAZY)
#endif /* RTLD_GLOBAL */
#elif defined(DL_LAZY)
#define GIIOPENLIB(filename)		dlopen((filename), DL_LAZY)
#define GIIOPENLIBGLOBAL(filename)	dlopen((filename), DL_LAZY)
#else
#error This system has an unknown dlopen() call !!!
#endif /* RTLD_LAZY */
#define GIIGETSYM(handle,sym)	dlsym((handle),(sym))
#define GIICLOSELIB(handle)	dlclose((handle))
#endif /* _WIN32 */

#ifdef __OpenBSD__
#define GII_SYMPREFIX		"_"
#else
#define GII_SYMPREFIX		""
#endif

#define GII_DLINIT_SYM		GII_SYMPREFIX##"GIIdlinit"

#include <ggi/internal/gii.h>

/* Open the dynamic libary requested
 */
gii_dlhandle *_giiLoadDL(const char *filename)
{
	gii_dlhandle hand,*hp;

	DPRINT_LIBS("_giiLoadDL(\"%s\") called \n", filename);

	hand.handle=GIIOPENLIB(filename);

	DPRINT_LIBS("hand.handle=%p\n",hand.handle);
	if (hand.handle==NULL) 
		return NULL;

	hand.init = (giifunc_init*) GIIGETSYM(hand.handle,GII_DLINIT_SYM);

	DPRINT_LIBS("hand.init=%p\n",hand.init);
	if (hand.init == NULL ||
	    (hp = (gii_dlhandle *) malloc(sizeof(gii_dlhandle))) == NULL) {
		GIICLOSELIB(hand.handle);
		return NULL;
	}
	hand.next = NULL;
	memcpy(hp, &hand, sizeof(gii_dlhandle));

	return hp;
}

int _giiCloseDL(gii_dlhandle *hand) {
	GIICLOSELIB(hand->handle);

	return 0;
}
