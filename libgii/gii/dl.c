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
	char *sym, *loc;
	void * _;
	
	/* XXX Version is not used, make it use the match state instead? */
	DPRINT_LIBS("_giiLoadDL(\"%s\",\"%s\") called \n", name,
		    version ? version : "(NULL)");
	
	_ = NULL;
	hp = NULL;
	while(ggMatchConfig(_giiconfhandle, name, &loc, &sym, &_)) {
		DPRINT_LIBS("match: location=\"%s\" symbol=\"%s\"\n",loc, sym);
		if ((hand.handle = ggOpenBundle(loc)) == NULL) {
			DPRINT_LIBS("cannot open bundle at \"%s\".\n",loc);
			continue;
		}
		if (sym == NULL) sym = GII_DLINIT_SYM;
		if ((hand.init = ggSearchBundle(hand.handle, sym)) == NULL) {
			DPRINT_LIBS("symbol \"%s\" not found.\n");
			ggCloseBundle(hand.handle);
			continue;
		}
		if((hp = malloc(sizeof(*hp))) == NULL) {
			DPRINT_LIBS("mem error.\n");
			ggCloseBundle(hand.handle);
			break;
		}
		memcpy(hp, &hand, sizeof(gii_dlhandle));
		break;
	}
	return hp;
}

int _giiCloseDL(gii_dlhandle *hand) {
	ggCloseBundle(hand->handle);
	return 0;
}
