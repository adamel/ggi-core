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

#define FOREACH_API(rlm, a) GG_LIST_FOREACH(a, &(rlm->_apis), _others)
#define REMOVE_API(rlm, a)  GG_LIST_REMOVE(a, _others)
#define APPEND_API(rlm, a)  GG_LIST_INSERT_HEAD(&(rlm->_apis), a, _others)

#define FOREACH_STEM(rlm, s) GG_LIST_FOREACH(s, &(rlm->_stems), _others)
#define REMOVE_STEM(rlm, s)  GG_LIST_REMOVE(s, _others)
#define APPEND_STEM(rlm, s)  GG_LIST_INSERT_HEAD(&(rlm->_stems), s, _others)

/*
** Realm initialisation
*/
int ggInitRealm(gg_realm_t realm,
		int stem_alloc,
		ggfunc_stem_init_t stem_init,
		ggfunc_stem_finalize_t stem_finalize)
{
	DPRINT_API("ggInitRealm(realm=%p, stem_alloc=%i, stem_init=%p, stem_finalize=%p).\n", realm, stem_alloc, stem_init, stem_finalize);
	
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
	
	DPRINT_API("ggGetAPI(realm=%p, name=\"%s\", ref=%i).\n", realm, api->name, ref);
	
	if (realm == NULL) realm = _realm;
	
	FOREACH_API(realm, api) {
		if(!strcmp(api->name, name)) {
			if (ref) api->_usage++;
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

	DPRINT_API("ggNewAPI(realm=%p, name=\"%s\", alloc=%i).\n", realm, name, alloc);
	
	if (realm == NULL) realm = _realm;
	
	/* check that the API is not already registered */
	if(ggGetAPI(realm, name, 0)) {
		DPRINT_API("API \"%s\" already registered.\n", name);
		return NULL;
	}
	if (alloc < 0) alloc = 0;
	if((api = calloc(1, sizeof(*api) + alloc)) == NULL) {
		DPRINT_API("API \"%s\" already registered .\n", name);
		return NULL;
	}
	
	api->id = realm->_api_ids++;
	api->name = name;
	api->_usage = 1;
	api->_realm = realm;
	APPEND_API(realm, api);
	
	return api;
}

int ggDelAPI(gg_api_t api, int force) {
	int usage;

	DPRINT_API("ggDelAPI(\"%s\", force=%i).\n", api->name, force);
	
	if(api->_usage) {
		if(force) {
			/* XXX detach from all stem*/
			api->_usage = 0;
		} else {
			api->_usage--;
		}
	}
	usage = api->_usage;
	if(usage == 0) {
		if (api->_ops.exit)
			(api->_ops.exit(api));
		REMOVE_API(api->realm, api);
		free(api);
	}
	
	return usage;
}

int ggAttachAPI(gg_api_t api, gg_stem_t stem) {
	struct gg_api_slot * slot;
	int res;
	
	DPRINT_API("ggAttachAPI(\"%s\", stem=%p).\n", api->name, stem);
	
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
	
	if(api->_alloc) {
		slot->priv = calloc(1, api->_alloc);
		if (slot->priv == NULL) {
			DPRINT_API("*** no mem.\n");
			return GGI_ENOMEM;
		}
	}
	
	DPRINT_API("private data: %i bytes at %p.\n", api->_alloc, slot->priv);
	
	if(api->_ops.attach) {
		res = api->_ops.attach(api, stem);
		if(res) {
			DPRINT_API("*** attach cb failed.\n");
			if (slot->priv)
				free(slot->priv);
			return res;
		}
	}
	
	slot->usage = 1;
	
	api->_usage++;
	
	/* 
	** XXX here a changed notification should be issued.
	*/
	
	return GGI_OK;
}

int ggDetachAPI(gg_api_t api, gg_stem_t stem) {
	struct gg_api_slot * slot;
	int res;
	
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
		if(api->_ops.detach) {
			res = api->_ops.detach(api, stem);
			if(res) {
				DPRINT_API("*** detach cb failed.\n");
				return res;
			}
		}
		if (slot->priv)
			free(slot->priv);
		slot->usage = 0;
		api->_usage--;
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
	
	if ((stem = calloc(1, sizeof(*stem) + realm->_stem_alloc)) == NULL) {
		DPRINT_API("*** no mem\n");
		return NULL;
	}
	
	stem->_realm = realm;
	if(realm->_stem_init) {
		if(realm->_stem_init(stem)) {
			DPRINT_API("*** init cb failed.\n");
			free(stem);
			return NULL;
		}
	}
	APPEND_STEM(realm, stem);
	return stem;
}

void ggDelStem(gg_stem_t stem) {
	gg_realm_t realm;
	
	DPRINT_API("ggDelStem(%p).\n", stem);
	
	realm = stem->_realm;
	
	/* XXX force detach all APIs */
	
	REMOVE_STEM(realm, stem);
	if(realm->_stem_finalize) {
		realm->_stem_finalize(stem);
	}
	free(stem);
}
