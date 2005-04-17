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


/*
**  Notes:
**
**    - This implementation is not thread-safe.
**    - "OUT" mark places where foreign code is called.
*/

#include "plat.h"
#include <stdlib.h>
#include <string.h>

#include <ggi/gg-api.h>
#include <ggi/errors.h>
#include <ggi/internal/gg_debug.h>


#define API_LOCK   ggLock(_api_lock);
#define API_UNLOCK ggUnlock(_api_lock);

#define STEM_LOCK(s)   ggLock(s->lock);
#define STEM_UNLOCK(s) ggLock(s->unlock);


#define FOREACH_API(rlm, a)  GG_LIST_FOREACH(a, &(rlm->_apis), _others)
#define REMOVE_API(rlm, a)   GG_LIST_REMOVE(a, _others)
#define APPEND_API(rlm, a)   GG_LIST_INSERT_HEAD(&(rlm->_apis), a, _others)

#define FOREACH_STEM(rlm, s) GG_LIST_FOREACH(s, &(rlm->_stems), _others)
#define REMOVE_STEM(rlm, s)  GG_LIST_REMOVE(s, _others)
#define APPEND_STEM(rlm, s)  GG_LIST_INSERT_HEAD(&(rlm->_stems), s, _others)


/* Default realm */

static struct gg_realm *_realm = NULL;

int ggInstallRealm(struct gg_realm *realm)
{
	DPRINT_API("ggInstallRealm(realm=%p).\n", realm);
	
	if (realm == NULL) {
		if (_realm) {
			return GGI_EBUSY;
		}
		if((realm = _realm = calloc(1, sizeof(*realm))) == NULL) {
			return GGI_ENOMEM;
		}
		
	}
	
	if (realm->_stem_alloc < sizeof(struct gg_stem))
		realm->_stem_alloc = sizeof(struct gg_stem);
	
	realm->_api_ids       = 0;
	GG_LIST_INIT(&(realm->_stems));
	GG_LIST_INIT(&(realm->_apis));
	
	return GGI_OK;
}

struct gg_api *ggGetAPI(struct gg_realm *realm, const char *name)
{
	struct gg_api *api;
	
	DPRINT_API("ggGetAPI(realm=%p, name=\"%s\").\n", realm, name);
	
	if (realm == NULL) realm = _realm;
	
	FOREACH_API(realm, api) {
		if(!strcmp(api->name, name)) {
			return api;
		}
	}
	
	return NULL;
}


int ggInstallAPI(struct gg_realm *realm, struct gg_api* api)
{
	
	DPRINT_API("ggInstallAPI(realm=%p, api=%p).\n", realm, api);
	
	if (realm == NULL) realm = _realm;
	
	if(ggGetAPI(realm, api->name)) {
		DPRINT_API("API \"%s\" already registered.\n", api->name);
		return GGI_EBUSY;
	}
	
	if (api->alloc < 0)
		api->alloc = 0;
	
	api->id     = realm->_api_ids++;
	api->_ref   = 0;
	api->_realm = realm;
	APPEND_API(realm, api);
	
	return GGI_OK;
}


int ggRemoveAPI(struct gg_api *api)
{
	
	DPRINT_API("ggRemoveAPI(\"%s\").\n", api->name);
	
	if(api->_ref) {
		/*
		  if(force == 0) {
		  
		  return GGI_EBUSY;
		  } else {
		  
		  }
		*/
		DPRINT_API("API is busy ref = %i\n", api->_ref);
		return GGI_EBUSY;
	}
	
	if (api->ops.exit) /* OUT */
		(api->ops.exit(api));
	
	REMOVE_API(api->realm, api);
	api->_realm = NULL;
	
	return GGI_OK;
}



int ggAttachAPI(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api_slot * slot;
	int res;
	
	DPRINT_API("ggAttachAPI(\"%s\", stem=%p).\n", api->name, stem);
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "api and stem do not belong to the same realm.\n");
	
	/* alloc more slots in the api slot vector if needed */
	
	if (api->id >= stem->_api_num) {
		DPRINT_API("allocating %i extra slots", api->id + 1 - stem->_api_num);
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
		bzero(slot + stem->_api_num,
		      sizeof(*slot)*(api->id + 1 - stem->_api_num));
		stem->_api_slots = slot;
		stem->_api_num   = api->id + 1;
	}
	
	slot = stem->_api_slots + api->id;
	
	if (slot->_ref) {
		DPRINT_API("*** api already there.\n");
		return GGI_EBUSY;
	}
	
	if(api->alloc) {
		slot->_priv = calloc(1, api->alloc);
		if (slot->_priv == NULL) {
			DPRINT_API("*** no mem.\n");
			return GGI_ENOMEM;
		}
	}
	
	DPRINT_API("private data: %i bytes at %p.\n",api->alloc,slot->_priv);
	
	if(api->ops.attach) { /* OUT */
		res = api->ops.attach(api, stem);
		if(res) {
			DPRINT_API("*** attach cb failed.\n");
			if (slot->_priv)
				free(slot->_priv);
			return res;
		}
	}
	
	slot->_ref = 1;
	api->_ref++;
	
	/* Notify all api on the stem */
	ggNotifyChange(api, stem, GG_API_CHANGE_ATTACHED);
	
	return GGI_OK;
}


int ggDetachAPI(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api_slot * slot;
	int res;
	
	DPRINT_API("ggDetachAPI(\"%s\", %p).\n", api->name, stem);
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "api and stem do not belong to the same realm.\n");
	
	DPRINT_API("detaching api->id=%i from stem->api_num=%i.\n", api->id, stem->_api_num);
	
	if (api->id >= stem->_api_num) {
		DPRINT_API("*** api not there (not enough slots).\n");
		return GGI_ENOTFOUND;
	}
	
	slot = stem->_api_slots + api->id;
	switch (slot->_ref) {
	case 0:
		DPRINT_API("*** api not there (slot ref is 0).\n");
		return GGI_ENOTFOUND;
	case 1:
		if(api->ops.detach) { /* OUT */
			res = api->ops.detach(api, stem);
			if(res) {
				DPRINT_API("*** detach cb failed.\n");
				return res;
			}
		}
		if (slot->_priv)
			free(slot->_priv);
		slot->_ref = 0;
		api->_ref--;
		
		/* Notify all api on the stem */
		ggNotifyChange(api, stem, GG_API_CHANGE_DETACHED);
		
		return GGI_OK;
	default:
		break;
	}
	
	DPRINT_API("*** api still in use (refcount=%i).\n", slot->_ref);
	
	return GGI_EBUSY;
}



struct gg_stem *ggNewStem(struct gg_realm *realm)
{
	struct gg_stem *stem;
	
	DPRINT_API("ggNewStem(%p).\n", realm);
	
	if (realm == NULL) realm = _realm;
	
	if ((stem = calloc(1, sizeof(*stem) + realm->_stem_alloc)) == NULL) {
		DPRINT_API("*** no mem\n");
		return NULL;
	}
	
	stem->_realm = realm;
	if(realm->_stem_init) { /* OUT */
		if(realm->_stem_init(stem)) {
			DPRINT_API("*** init cb failed.\n");
			free(stem);
			return NULL;
		}
	}
	APPEND_STEM(realm, stem);
	return stem;
}



void ggDelStem(struct gg_stem *stem)
{
	struct gg_realm *realm;
	
	DPRINT_API("ggDelStem(%p).\n", stem);
	
	realm = stem->_realm;
	
	/* XXX force detach all APIs */
	
	REMOVE_STEM(realm, stem);
	if(realm->_stem_finalize) {
		/* OUT */
		realm->_stem_finalize(stem);
	}
	free(stem);
}


void ggNotifyChange(struct gg_api *api, struct gg_stem *stem, unsigned int code)
{
	struct gg_api *target;
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "api and stem do not belong to the same realm.\n");
	
	FOREACH_API(stem->_realm, target) {
		if (target == api) continue;
		if STEM_HAS_API(stem, target) {
			if (target->ops.changed) /* OUT */
				target->ops.changed(target, stem, api, code);
		}
	}
}
