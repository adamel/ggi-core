/* $Id$
***************************************************************************

   LibGG - Realms, api and more

   Copyright (C) 2005  Eric Faurot [eric.faurot@gmail.com]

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

#include "plat.h"
#include <stdlib.h>
#include <string.h>

#include <ggi/gg-api.h>
#include <ggi/errors.h>
#include <ggi/internal/gg_debug.h>

/* Default realm */
static gg_realm_t _realm = NULL;

#define FOREACH_API(realm, a) GG_LIST_FOREACH(a, &(realm->_apis), others)
#define REMOVE_API(realm, a)  GG_LIST_REMOVE(a, others)
#define APPEND_API(realm, a)  GG_LIST_INSERT_HEAD(&(realm->_apis), a, others)

#define FOREACH_STEM(realm, s) GG_LIST_FOREACH(s, &(realm->_stems), others)
#define REMOVE_STEM(realm, s)  GG_LIST_REMOVE(s, others)
#define APPEND_STEM(realm, s)  GG_LIST_INSERT_HEAD(&(realm->_stems), s, others)

/*
** Realm initialisation
*/
int ggInitRealm(gg_realm_t realm,
		int stem_alloc,
		ggfunc_stem_init_t stem_init,
		ggfunc_stem_finalize_t stem_finalize)
{
	
	if (stem_alloc < 0) stem_alloc = 0;
	
	if (realm == NULL) {
		if (_realm) {
			return GGI_EBUSY;
		}
		if((realm = _realm = calloc(1, sizeof(*realm))) == NULL) {
			return GGI_ENOMEM;
		}
	}
	
	realm->_api_ids = 0;
	realm->_stem_alloc = stem_alloc;
	realm->_stem_init = stem_init;
	realm->_stem_finalize = stem_finalize;
	
	GG_LIST_INIT(&(realm->_stems));
	GG_LIST_INIT(&(realm->_apis));
	
	return GGI_OK;
}

/*
** API implementation
*/
gg_api_t ggGetAPI(gg_realm_t realm, const char *name, int ref) {
	gg_api_t api;
	
	if (realm == NULL) realm = _realm;
	
	FOREACH_API(realm, api) {
		if(!strcmp(api->name, name)) {
			if (ref) api->usage++;
			return api;
		}
	}
	
	return NULL;
}

/*
** Register a new API to the realm.
**
** @name:  canonical name for this API. This name will not be copied, it
**         belongs to the library code, so do not change it afterwards.
** @alloc: extra size alloced for this API.
*/
gg_api_t ggNewAPI(gg_realm_t realm, const char *name, int alloc) {
	gg_api_t api;
	
	if (realm == NULL) realm = _realm;
	
	/* check that the API is not already registered */
	if(ggGetAPI(realm, name, 0)) {
		DPRINT_API("API \"%s\" already registered.\n",name);
		return NULL;
	}
	if (alloc < 0) alloc = 0;
	if((api = calloc(1, sizeof(*api) + alloc)) == NULL) {
		DPRINT_API("API \"%s\" already registered .\n"%name);
		return NULL;
	}
	
	api->id = realm->_apiIDs++;
	api->name = name;
	api->_api_usage = 1;
	APPEND_API(realm, api);
	
	return api;
}

int ggDelAPI(gg_api_t api, int force) {
	int usage;
	
	if(api->_api_usage) {
		if(force) {
			/* XXX detach from all stem*/
			api->_api_usage = 0;
		} else {
			api->_api_usage--;
		}
	}
	usage = api->_api_usage;
	if(usage == 0) {
		if (api->apiops->exit)
			(api->apiops->exit(api));
		REMOVE_API(api->realm, api);
		free(api);
	}
	
	return usage;
}

int ggAttachAPI(gg_api_t api, gg_stem_t stem) {
	struct gg_api_slot * slot;
	int res;
	
	DPRINT_API("ggAttachAPI(\"%s\", %p).\n", api->name, stem);
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "api and stem do not belong to the same realm.\n");
	
	/* alloc more slots in the api slot vector if needed */
	
	if (api->id >= stem->_api_num) {
		if (stem->_api_slots) {
			slot = realloc(stem->_api_slots,
				       sizeof(*slot)*(api->id+1));
		} else {
			slot = malloc(sizeof(*slot)*(api->id+1));
		}
		if (slot == NULL) {
			DPRINT_API("*** no mem.\n");
			return GGI_ENOMEM;
		}
		bzero(slot + stem->_api_num, api->id + 1 - stem->_api_num);
		stem->_api_slots = slot;
		stem->_api_num   = api->id;
	}
	
	slot = stem->_api_slots + api->id;
	
	if (slot->usage) {
		DPRINT_API("*** api already there.\n");
		return GGI_EBUSY;
	}
	
	if(api->_api_alloc) {
		slot->priv = calloc(1, api->_api_alloc);
		if (slot->priv == NULL) {
			DPRINT_API("*** no mem.\n");
			return GGI_ENOMEM;
		}
	}
	
	if(api->ops.attach) {
		res = api->ops.attach(api, stem);
		if(res) {
			DPRINT_API("*** attach cb failed.\n");
			if (slot->priv)
				free(slot->priv);
			return res;
		}
	}
	
	slot->usage = 1;
	
	api->_api_usage++;
	
	/* 
	** XXX here a changed notification should be issued.
	*/
	
	return GGI_OK;
}

int ggDetachAPI(gg_api_t api, gg_stem_t stem) {
	struct gg_api_slot * slot;
	
	DPRINT_API("ggDetachAPI(\"%s\", %p).\n", api->name, stem);
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "api and stem do not belong to the same realm.\n");
	
	/* alloc more slots in the api slot vector if needed */
	if (api->id >= stem->_api_num) {
		DPRINT_API("*** api not there.\n");
		return GGI_ENOTFOUND;
	}
	
	slot = stem->_api_slots + api->id;
	switch (slot->usage) {
	case 0:
		DPRINT_API("*** api not there.\n");
		return GGI_ENOTFOUND;
	case 1:
		if(api->ops.detach) {
			res = api->ops.detach(api, stem);
			if(res) {
				DPRINT_API("*** detach cb failed.\n");
				return res;
			}
		}
		if (slot->priv)
			free(slot->priv);
		slot->usage = 0;
		api->_api_usage--;
		return GGI_OK;
	default:
		break;
	}
	
	DPRINT_API("*** api still in use (refcount=%i).\n", slot->usage);
	return GGI_EBUSY;
}

/*
 * Stem interface
 */
gg_stem_t ggNewStem(gg_realm_t realm) {
	gg_stem_t stem;
	
	DPRINT_API("ggNewStem(%p).\n", realm);
	
	if (realm == NULL) realm = _realm;
	
	if ((stem = calloc(1, struct(*stem) + realm->_stem_alloc)) == NULL) {
		DPRINT_API("*** no mem\n");
		return NULL;
	}
	
	stem->_realm = realm;
	if(realm->_init_stem) {
		if(realm->_init_stem(stem)) {
			DPRINT_API("*** init cb failed.\n");
			free(stem);
			return NULL;
		}
	}
	APPEND_STEM(realm->stems, stem);
	return stem;
}

void ggDelStem(gg_stem_t stem) {
	
	/* XXX force detach all APIs */
	
	REMOVE_STEM(stem->realm, stem);
	if(realm->_finalize_stem) {
		realm->_finalize_stem(stem);
	}
	free(stem);
}
