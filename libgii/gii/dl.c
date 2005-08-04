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

#include "config.h"

#include <ggi/internal/gg.h>
#include <ggi/internal/gii.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/internal/gg_replace.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define GII_SYMNAME_MAX		255
#define GII_SYMNAME_PREFIX	"GIIdl_"
#define GII_DLINIT_SYM		"GIIdlinit"



/* Open the dynamic libary requested
 */
gii_dlhandle *_giiLoadDL(const char *name, const char *version)
{
	gii_dlhandle hand,*hp;
	struct gg_location_iter match;
	char symname[GII_SYMNAME_MAX+1], *extptr;
	const char *nameptr;
	
	/* XXX Version is not used, make it use the match state instead? */
	DPRINT_LIBS("_giiLoadDL(\"%s\",\"%s\") called \n", name,
		    version ? version : "(NULL)");
	
	hp = NULL;
	match.name = name;
	match.config = _giiconfhandle;
	ggConfigIterLocation(&match);
	GG_ITER_FOREACH(&match) {
		DPRINT_LIBS("match: location=\"%s\" symbol=\"%s\"\n",
			    match.location, match.symbol);
		if ((hand.handle = ggGetScope(match.location)) == NULL) {
			DPRINT_LIBS("cannot open bundle at \"%s\".\n",match.location);
			continue;
		}
		if (match.symbol == NULL) {
			nameptr = (const char *)strrchr(match.location, '/');
			if (!nameptr) {
				nameptr = name;
			} else {
				nameptr++;
			}
			snprintf(symname, GII_SYMNAME_MAX+1, "%s%s",
					GII_SYMNAME_PREFIX, nameptr);
			extptr = strrchr(symname, '.');
			if (extptr) {
				*extptr = '\0';
			}
			match.symbol = (const char *)symname;
			DPRINT_LIBS("Try to find symbol \"%s\"\n", match.symbol);
		}
		if ((hand.init = ggFromScope(hand.handle, match.symbol)) == NULL) {
			DPRINT_LIBS("symbol \"%s\" not found.\n", match.symbol);
			ggDelScope(hand.handle);
			continue;
		}
		if ((hp = malloc(sizeof(*hp))) == NULL) {
			DPRINT_LIBS("mem error.\n");
			ggDelScope(hand.handle);
			break;
		}
		memcpy(hp, &hand, sizeof(gii_dlhandle));
		break;
	}
	GG_ITER_DONE(&match);
	return hp;
}

int _giiCloseDL(gii_dlhandle *hand) {
	ggDelScope(hand->handle);
	return 0;
}
