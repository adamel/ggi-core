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

#include <ggi/internal/gg.h>
#include <ggi/internal/gii.h>
#include <ggi/internal/gii_debug.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* Open the dynamic libary requested
 */
gii_dlhandle *_giiLoadDL(const char *name, const char *version)
{
	gii_dlhandle hand,*hp;
	char *sym, *loc, *filename;
	
	DPRINT_LIBS("_giiLoadDL(\"%s\",\"%s\") called \n", name,
		    version ? version : "(NULL)");
	
	if ((filename = ggMatchConfig(_giiconfhandle,name,version)) == NULL) {
		return NULL;
	}
	
	/* if ':' is found in the name, the rest is the symbol */
	for(sym=filename; *sym; sym++)
		if (*sym == ':') {
			break;
		}
	if (*sym) {
		loc = malloc(sym-filename+1);
		if(loc == NULL) { return NULL; }
		strlcpy(loc, filename, sym-filename+1);
		sym++;
		DPRINT_LIBS("location=\"%s\" symbol=\"%s\"\n",loc, sym);
		hand.handle = ggOpenBundle(loc);
		free(loc);
	}
	else {
		DPRINT_LIBS("location=\"%s\" default symbol\n",filename);
		hand.handle = ggOpenBundle(filename);
	}
	
	DPRINT_LIBS("hand.handle=%p\n",hand.handle);
	if (hand.handle==NULL) 
		return NULL;
	
	if (*sym)
		hand.init = ggSearchBundle(hand.handle, sym);
	else
		hand.init = ggSearchBundle(hand.handle, GII_DLINIT_SYM);
	
	DPRINT_LIBS("hand.init=%p\n",hand.init);
	if (hand.init == NULL ||
	    (hp = (gii_dlhandle *) malloc(sizeof(gii_dlhandle))) == NULL) {
		ggCloseBundle(hand.handle);
		return NULL;
	}
	memcpy(hp, &hand, sizeof(gii_dlhandle));
	
	return hp;
}

int _giiCloseDL(gii_dlhandle *hand) {
	ggCloseBundle(hand->handle);
	return 0;
}
