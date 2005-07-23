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

#include <ggi/gg.h>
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

int
ggInstallRealm(struct gg_realm *realm)
{
	DPRINT_API("ggInstallRealm(realm=%p)\n", realm);
	
	if (realm == NULL) {
		if (_realm)
			return GGI_EBUSY;
		if((realm = _realm = calloc(1, sizeof(*realm))) == NULL)
			return GGI_ENOMEM;
	}
	
	if (realm->_stem_alloc < sizeof(struct gg_stem))
		realm->_stem_alloc = sizeof(struct gg_stem);
	
	realm->_api_ids = 0;
	GG_LIST_INIT(&(realm->_stems));
	GG_LIST_INIT(&(realm->_apis));
	
	return GGI_OK;
}


struct gg_api *
ggGetAPIByName(struct gg_realm *realm, const char *name)
{
	struct gg_api *api;
	
	DPRINT_API("ggGetAPIByName(realm=%p, name=\"%s\")\n", realm, name);
	
	if (realm == NULL)
		realm = _realm;
	
	FOREACH_API(realm, api)
		if(!strcmp(api->name, name))
			break;
	
	return api;
}


struct gg_api *
ggGetAPIByID(struct gg_realm *realm, int id)
{
	struct gg_api *api;
	
	DPRINT_API("ggGetAPIByID(realm=%, id=%i)\n", realm, id);
	
	if (realm == NULL)
		realm = _realm;
	
	FOREACH_API(realm, api)
		if(api->id == id)
			break;
	
	return api;
}


int
ggInitAPI(struct gg_realm *realm, struct gg_api* api)
{
	int err;
	
	if ((err = ggInit()))
		return err;
	
	DPRINT_API("ggInitAPI(realm=%p, api=%p)\n", realm, api);
	
	if (realm == NULL)
		realm = _realm;
	
	if (api->_realm != NULL) {
		if (api->_realm == realm)
			goto skip;
		DPRINT_API("! API \"%s\" already bound to realm %p.\n",
			   api->name, api->_realm);
		return GGI_EBUSY;
	}
	
	if(ggGetAPIByName(realm, api->name)) {
		DPRINT_API("! API named \"%s\" already in realm.\n",api->name);
		return GGI_EBUSY;
	}
	
	if (api->alloc < 0)
		api->alloc = 0;
	
	api->id = realm->_api_ids++;
	api->_stemcount = 0;
	api->_initcount = 0;
	api->_realm = realm;
	APPEND_API(realm, api);
	
	if (api->ops.init)
		if((err = api->ops.init(api))) { /* OUT */
			/* Only if init did not add another API.. */
			if (api->id == realm->_api_ids - 1) 
				realm->_api_ids--;
			REMOVE_API(realm, api);
			api->_realm = NULL;
			return GGI_EUNKNOWN;
		}
	
	DPRINT_API("- new API \"%s\" registered with id %i.\n",api->name,api->id);
	
skip:
	return api->_initcount++;
}


int
ggExitAPI(struct gg_api *api)
{
	int left;
	
	DPRINT_API("ggExitAPI(\"%s\")\n", api->name);
	
	if(api->_realm == NULL) {
		DPRINT_API("! API \"%s\" is not installed.\n", api->name);
		return GGI_ENOTALLOC;
	}
	
	if(api->_stemcount) {
		DPRINT_API("- API is still attached on %i stem(s).\n",
			   api->_stemcount);
		return GGI_EBUSY;
	}
	
	left = --api->_initcount;
	if (left)
		return left;
	
	if (api->ops.exit)
		(api->ops.exit(api)); /* OUT */
	
	REMOVE_API(api->realm, api);
	api->_realm = NULL;
	
	ggExit();
	
	return GGI_OK;
}



int
ggAttachAPI(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api_slot * slot;
	struct gg_api_change obs_data;
	int res;
	
	DPRINT_API("ggAttachAPI(\"%s\", stem=%p)\n", api->name, stem);
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "- api and stem do not belong to the same realm.\n");
	
	/* alloc more slots in the api slot vector if needed */
	
	if (api->id >= stem->_api_num) {
		DPRINT_API("- allocating %i extra slots.\n", api->id + 1 - stem->_api_num);
		if (stem->_api_slots)
			slot = realloc(stem->_api_slots,
				       sizeof(*slot)*(api->id+1));
		else
			slot = malloc(sizeof(*slot)*(api->id+1));
		
		if (slot == NULL) {
			DPRINT_API("! could not expand api slots.\n");
			return GGI_ENOMEM;
		}
		bzero(slot + stem->_api_num,
		      sizeof(*slot)*(api->id + 1 - stem->_api_num));
		stem->_api_slots = slot;
		stem->_api_num   = api->id + 1;
	}
	
	slot = stem->_api_slots + api->id;
	
	if (slot->_attachcount)
		goto skip;
	
	DPRINT_API("- attaching for the first time.\n");
	slot->_attachcount = 0;
	
	if(api->alloc) {
		slot->_priv = calloc(1, api->alloc);
		if (slot->_priv == NULL) {
			DPRINT_API("! could not alloc mem for api priv data.\n");
			return GGI_ENOMEM;
		}
	}
	
	DPRINT_API("- private data: %i bytes at %p.\n",api->alloc,slot->_priv);
	
	if(api->ops.attach) {
		res = api->ops.attach(api, stem); /* OUT */
		if(res) {
			DPRINT_API("! API attach callback failed.\n");
			if (slot->_priv)
				free(slot->_priv);
			return res;
		}
	}
	
	api->_stemcount++;
	
	/* Notify all observers */
	obs_data.api = api;
	obs_data.code = GG_API_ATTACHED;
	ggTellObservers(&stem->_api_change, &obs_data);
skip:
	return slot->_attachcount++;
}


int
ggDetachAPI(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api_slot * slot;
	struct gg_api_change obs_data;
	int res;
	
	DPRINT_API("ggDetachAPI(\"%s\", %p)\n", api->name, stem);
	
	APP_ASSERT((api->_realm == stem->_realm),
		   "! api and stem do not belong to the same realm.\n");
	
	if (!STEM_HAS_API(stem, api)) {
		DPRINT_API("! api not attached.\n");
		return GGI_ENOTALLOC;
	}
	
	slot = stem->_api_slots + api->id;
	
	if(--slot->_attachcount > 0)
		goto skip;
	
	DPRINT_API("- really detaching.\n");
	
	if(api->ops.detach) {
		res = api->ops.detach(api, stem); /* OUT */
		if(res) {
			/* XXX force? */
			DPRINT_API("! detach callback failed.\n");
			slot->_attachcount++;
			return res;
		}
	}
	
	if (slot->_priv)
		free(slot->_priv);
	
	api->_stemcount--;
	
	/* Notify all observers */
	/* XXX: do this before? */
	obs_data.api = api;
	obs_data.code = GG_API_DETACHED;
	ggTellObservers(&stem->_api_change, &obs_data);
	
skip:	
	return slot->_attachcount;
}



struct gg_stem *
ggNewStem(struct gg_realm *realm)
{
	struct gg_stem *stem;
	
	DPRINT_API("ggNewStem(%p)\n", realm);
	
	if (realm == NULL)
		realm = _realm;
	
	if ((stem = calloc(1, sizeof(*stem) + realm->_stem_alloc)) == NULL) {
		DPRINT_API("! could no alloc stem\n");
		return NULL;
	}
	
	GG_LIST_INIT(&(stem->_api_change.observers));
	
	stem->_realm = realm;
	if(realm->_stem_init) {
		if(realm->_stem_init(stem)) { /* OUT */
			DPRINT_API("! init callback failed.\n");
			free(stem);
			return NULL;
		}
	}
	
	APPEND_STEM(realm, stem);
	return stem;
}


void
ggDelStem(struct gg_stem *stem)
{
	struct gg_realm *realm;
	struct gg_api *api;
	struct gg_observer * observer;
	int i;
	
	DPRINT_API("ggDelStem(%p)\n", stem);
	
	realm = stem->_realm;
	
	for(i = 0; i < stem->_api_num; i++)
		if (STEM_HAS_APIID(stem, i)) {
			api = ggGetAPIByID(realm, i);
			DPRINT_API("- detaching api \"%s\".\n", api->name);
			while(ggDetachAPI(api, stem));
		}
	
	/* No observer should be left */
	while((observer = GG_LIST_FIRST(&(stem->_api_change.observers)))) {
		DPRINT_API("! warning: deleting observer at %p.\n",observer);
		ggDelObserver(observer);
	}
	
	REMOVE_STEM(realm, stem);
	
	if(realm->_stem_finalize)
		realm->_stem_finalize(stem); /* OUT */
	
	free(stem);
}


struct gg_observer *
ggObserve(struct gg_observable *observable,
	  ggfunc_observer_callback *cb,
	  void *arg)
{
	struct gg_observer * observer;
	
	if((observer = calloc(1, sizeof(*observer))) == NULL)
		return NULL;
	
	observer->arg = arg;
	observer->cb = cb;
	GG_LIST_INSERT_HEAD(&(observable->observers), observer, _others);
	
	return observer;
}

void
ggTellObservers(struct gg_observable *observable, void *data)
{
	struct gg_observer *curr, *next;
	for (curr = GG_LIST_FIRST(&(observable->observers));
	     curr != NULL;
	     curr = next) {
		next = GG_LIST_NEXT(curr, _others);
		if(curr->cb(curr->arg, data)) {
			GG_LIST_REMOVE(curr, _others);
			free(curr);
		}
	}
}

void
ggDelObserver(struct gg_observer *observer)
{
	GG_LIST_REMOVE(observer, _others);
	free(observer);
}


struct gg_observable *
ggGetObservable(struct gg_api * api, struct gg_stem * stem, const char * name)
{
	if (api == NULL) {
		if (stem) {
			if (!strcmp(name, "apiChange"))
				return &stem->_api_change;
		}
		return NULL;
	}
	
	if (api->ops.get_observable)
		return api->ops.get_observable(api, stem, name);
	
	return NULL;
}
