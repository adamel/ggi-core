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

#define GII_DLINIT_SYM         "GIIdlinit"

#include "config.h"
#include <ggi/internal/gii.h>
#include <ggi/internal/gii_debug.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


static void _findBundleAndSymbolFor(const char *name, const char *version,
				    char ** location, char ** symbol) {
	*location = NULL;
	*symbol   = NULL;
	
	/* parse config file and look for the correct module location */
	
}

/* Open the dynamic libary requested */
gii_dlhandle *_giiLoadDL(const char *name, const char *version)
{
	gii_dlhandle hand, *hp;
	
	char * location;
	char * hooksym;
	
	GIIDPRINT_LIBS("_giiLoadDL(\"%s\",\"%s\") called \n", name,
		       version ? version : "(NULL)");
	
	/* 1) find the bundle and symbol name for the given module name */
	
	_findBundleAndSymbolFor(name, version, &location, &hooksym);
	
	if(location == NULL)
		return NULL;
	
	/* 2) load the bundle */
	
	hand.handle = ggLoadBundle(location);
	
	GIIDPRINT_LIBS("hand.handle=%p\n",hand.handle);
	if (hand.handle==NULL) 
		return NULL;
	
	/* 3) get the hook function; */
	
	hand.init = ggSearchBundle(hand.handle, hooksym);
	
	GIIDPRINT_LIBS("hand.init=%p\n",hand.init);
	
	if (hand.init == NULL ||
	    (hp = (gii_dlhandle *) malloc(sizeof(gii_dlhandle))) == NULL) {
		ggFreeBundle(hand.handle);
		return NULL;
	}
	
	memcpy(hp, &hand, sizeof(gii_dlhandle));
	
	return hp;
}

int _giiCloseDL(gii_dlhandle *hand) {
	ggFreeBundle(hand->handle);
	return 0;
}
