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
	
	int l;
	const char *loc;
	int start, stop;
	
	if ((loc = ggMatchConfig(_giiconfhandle, name, version)) == NULL) {
		/* Not found */
		*location = NULL;
		*symbol   = NULL;
		return;
	}
	
	start = 0;
	if (strncmp("/!builtin:", loc, 10) == 0) {
		start = 10;
	}
	
	stop = strlen(loc);
	for(;loc[start]; start++) {
		if (loc[start] == ':') {
			/* read symbol name from next */
			l = strlen(&loc[start+1]) + strlen("GIIdlinit_");
			
			*symbol   = malloc(l);
			*location = malloc(start);
			
			strncpy(*symbol, "GIIdlinit_", l);
			strncat(*symbol, &loc[start+1], l);
			strncpy(*location, loc, start);
			return;
		}
	}
	
	*location = strdup(loc);
	*symbol   = strdup("GIIdlinit");
}

/* Open the dynamic libary requested */
gii_dlhandle *_giiLoadDL(const char *name, const char *version)
{
	gii_dlhandle hand, *hp;
	
	char * location;
	char * hooksym;

	hp = NULL;
	hand.handle = NULL;
	
	GIIDPRINT_LIBS("_giiLoadDL(\"%s\",\"%s\") called \n", name,
		       version ? version : "(NULL)");
	
	_findBundleAndSymbolFor(name, version, &location, &hooksym);
	
	GIIDPRINT_LIBS("location=\"%s\" symbol=\"%s\"\n", location, hooksym);
	
	if(location == NULL || hooksym == NULL)
		goto bailout;
	
	hand.handle = ggLoadBundle(location);
	
	GIIDPRINT_LIBS("hand.handle=%p\n",hand.handle);
	if (hand.handle==NULL) 
		goto bailout;
	
	hand.init = ggSearchBundle(hand.handle, hooksym);
	
	GIIDPRINT_LIBS("hand.init=%p\n",hand.init);
	
	if (hand.init == NULL ||
	    (hp = (gii_dlhandle *) malloc(sizeof(gii_dlhandle))) == NULL) {
		goto bailout;
	}
	
	memcpy(hp, &hand, sizeof(gii_dlhandle));
	goto end;
bailout:
	if (hand.handle) ggFreeBundle(hand.handle);
end:
	if(location) free(location);
	if(hooksym) free(hooksym);
	return hp;
}

int _giiCloseDL(gii_dlhandle *hand) {
	ggFreeBundle(hand->handle);
	return 0;
}
