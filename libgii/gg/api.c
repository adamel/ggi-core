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

#define FOREACH_API(rlm, a) GG_LIST_FOREACH(a, &(rlm->apis), others)
#define REMOVE_API(rlm, a)  GG_LIST_REMOVE(a, others)
#define APPEND_API(rlm, a)  GG_LIST_INSERT_HEAD(&(rlm->apis), a, others)

#define FOREACH_STEM(rlm, s) GG_LIST_FOREACH(s, &(rlm->stems), others)
#define REMOVE_STEM(rlm, s)  GG_LIST_REMOVE(s, others)
#define APPEND_STEM(rlm, s)  GG_LIST_INSERT_HEAD(&(rlm->stems), s, others)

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
	
	realm->api_ids       = 0;
	realm->stem_alloc    = stem_alloc;
	realm->stem_init     = stem_init;
	realm->stem_finalize = stem_finalize;
	
	GG_LIST_INIT(&(realm->stems));
	GG_LIST_INIT(&(realm->apis));
	
	return GGI_OK;
}

/*
** API implementation
*/
gg_api_t ggGetAPI(gg_realm_t realm, const char *name) {
	gg_api_t api;
	
	DPRINT_API("ggGetAPI(realm=%p, name=\"%s\").\n", realm, name);
	
	if (realm == NULL) realm = _realm;
	
	FOREACH_API(realm, api) {
		if(!strcmp(api->name, name)) {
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
	if(ggGetAPI(realm, name)) {
		DPRINT_API("API \"%s\" already registered.\n", name);
		return NULL;
	}
	if (alloc < 0) alloc = 0;
	if((api = calloc(1, sizeof(*api) + alloc)) == NULL) {
		DPRINT_API("API \"%s\" already registered .\n", name);
		return NULL;
	}
	
	api->id    = realm->api_ids++;
	api->name  = name;
	api->usage = 0;
	api->realm = realm;
	APPEND_API(realm, api);
	
	return api;
}

int ggDelAPI(gg_api_t api, int force) {
	
	DPRINT_API("ggDelAPI(\"%s\", force=%i).\n", api->name, force);
	if(api->usage) {
		if(force == 0) {
			DPRINT_API("*** API usage = %i\n", api->usage);
			return GGI_EBUSY;
		} else {
			/* XXX force detach on all stems */
		}
	}
	if (api->ops.exit)
		(api->ops.exit(api));
	REMOVE_API(api->realm, api);
	free(api);
	return GGI_OK;
}

int ggAttachAPI(gg_api_t api, gg_stem_t stem) {
	struct gg_api_slot * slot;
	int res;
	
	DPRINT_API("ggAttachAPI(\"%s\", stem=%p).\n", api->name, stem);
	
	APP_ASSERT((api->realm == stem->realm),
		   "api and stem do not belong to the same realm.\n");
	
	/* alloc more slots in the api slot vector if needed */
	
	if (api->id >= stem->api_num) {
		DPRINT_API("allocating %i extra slots", api->id + 1 - stem->api_num);
		if (stem->api_slots) {
			slot = realloc(stem->api_slots,
				       sizeof(*slot)*(api->id+1));
		} else {
			slot = malloc(sizeof(*slot)*(api->id+1));
		}
		if (slot == NULL) {
			DPRINT_API("*** no mem.\n");
			return GGI_ENOMEM;
		}
		bzero(slot + stem->api_num,
		      sizeof(*slot)*(api->id + 1 - stem->api_num));
		stem->api_slots = slot;
		stem->api_num   = api->id + 1;
	}
	
	slot = stem->api_slots + api->id;
	
	if (slot->usage) {
		DPRINT_API("*** api already there.\n");
		return GGI_EBUSY;
	}
	
	if(api->alloc) {
		slot->priv = calloc(1, api->alloc);
		if (slot->priv == NULL) {
			DPRINT_API("*** no mem.\n");
			return GGI_ENOMEM;
		}
	}
	
	DPRINT_API("private data: %i bytes at %p.\n", api->alloc, slot->priv);
	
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
	api->usage++;
	
	/* Notify all api on the stem */
	ggNotifyChange(api, stem, GG_API_CHANGE_ATTACHED);
	
	return GGI_OK;
}

int ggDetachAPI(gg_api_t api, gg_stem_t stem) {
	struct gg_api_slot * slot;
	int res;
	
	DPRINT_API("ggDetachAPI(\"%s\", %p).\n", api->name, stem);
	
	APP_ASSERT((api->realm == stem->realm),
		   "api and stem do not belong to the same realm.\n");
	
	DPRINT_API("*** api->id=%i stem->api_num=%i.\n", api->id, stem->api_num);
	
	if (api->id >= stem->api_num) {
		DPRINT_API("*** api not there (not enough slots).\n");
		return GGI_ENOTFOUND;
	}
	
	slot = stem->api_slots + api->id;
	switch (slot->usage) {
	case 0:
		DPRINT_API("*** api not there (slot usage is null).\n");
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
		api->usage--;
		
		/* Notify all api on the stem */
		ggNotifyChange(api, stem, GG_API_CHANGE_DETACHED);
		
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
	
	if ((stem = calloc(1, sizeof(*stem) + realm->stem_alloc)) == NULL) {
		DPRINT_API("*** no mem\n");
		return NULL;
	}
	
	stem->realm = realm;
	if(realm->stem_init) {
		if(realm->stem_init(stem)) {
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
	
	realm = stem->realm;
	
	/* XXX force detach all APIs */
	
	REMOVE_STEM(realm, stem);
	if(realm->stem_finalize) {
		realm->stem_finalize(stem);
	}
	free(stem);
}

void ggNotifyChange(gg_api_t api, gg_stem_t stem, gg_change_code_t code) {
	gg_api_t target;
	
	APP_ASSERT((api->realm == stem->realm),
		   "api and stem do not belong to the same realm.\n");
	
	FOREACH_API(stem->realm, target) {
		if (target == api) continue;
		if HAS_API(stem, target) {
			if (target->ops.changed)
				target->ops.changed(target, stem, api, code);
		}
	}
}
