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
		if (_realm) {
			DPRINT_API("! default realm %p already installed.\n", _realm);
			return GGI_EBUSY;
		}
		
		if((realm = _realm = calloc(1, sizeof(*realm))) == NULL) {
			DPRINT_API("! can not alloc new default realm.\n");
			return GGI_ENOMEM;
		}
	}
	
	if (realm->_stem_alloc < sizeof(struct gg_stem))
		realm->_stem_alloc = sizeof(struct gg_stem);
	
	DPRINT_API("- realm %p installed with stem size %i.\n", realm, realm->_stem_alloc);
	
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
		if ((realm = _realm) == NULL) {
			DPRINT_API("! default realm not installed.\n");
			return NULL;
		}
	
	FOREACH_API(realm, api)
		if(!strcmp(api->name, name))
			break;
	
	return api;
}


struct gg_api *
ggGetAPIByID(struct gg_realm *realm, int id)
{
	struct gg_api *api;

	
	DPRINT_API("ggGetAPIByID(realm=%p, id=%i)\n", realm, id);
	
	if (realm == NULL)
		if ((realm = _realm) == NULL) {
			DPRINT_API("! default realm not installed.\n");
			return NULL;
		}
	
	FOREACH_API(realm, api)
		if(api->id == id)
			break;
	
	return api;
}


int
ggInitAPI(struct gg_realm *realm, struct gg_api* api)
{
	int err;
	
	DPRINT_API("ggInitAPI(realm=%p, api=%p)\n", realm, api);
	
	if (realm == NULL)
		if ((realm = _realm) == NULL) {
			DPRINT_API("! default realm not installed.\n");
			return GGI_ENOTFOUND;
		}
	
	if (api->_realm != NULL) {
		if (api->_realm == realm)
			goto skip;
		DPRINT_API("! api \"%s\" already bound to realm %p.\n",
			   api->name, api->_realm);
		return GGI_EBUSY;
	}
	
	if(ggGetAPIByName(realm, api->name)) {
		DPRINT_API("! api named \"%s\" already in realm.\n",api->name);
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
			DPRINT_API("! init failed with error %i.\n",err);
			/* Here we try to avoid wasting ids. So if the
			 * next id is this one plus one, we can reuse
			 * it. Otherwise it means another API was
			 * added during init */
			if (api->id == realm->_api_ids - 1) 
				realm->_api_ids--;
			REMOVE_API(realm, api);
			api->_realm = NULL;
			return GGI_EUNKNOWN;
		}
	
	DPRINT_API("- new api \"%s\" registered with id %i.\n",api->name,api->id);
	
skip:
	return api->_initcount++;
}


int
ggExitAPI(struct gg_api *api)
{
	int left;
	
	DPRINT_API("ggExitAPI(api=%p)\n", api);
	
	if(api->_realm == NULL) {
		DPRINT_API("! api \"%s\" is not installed.\n", api->name);
		return GGI_ENOTALLOC;
	}
	
	if(api->_stemcount) {
		DPRINT_API("- api \"%s\" is still attached on %i stem(s).\n",
			   api->name,
			   api->_stemcount);
		return GGI_EBUSY;
	}
	
	left = --api->_initcount;
	if (left) {
		DPRINT_API("- api \"%s\" has %i invication left.\n", api->name, left);
		return left;
	}
	
	DPRINT_API("- really closing api \"%s\".\n", api->name);
	
	if (api->ops.exit)
		(api->ops.exit(api)); /* OUT */
	
	REMOVE_API(api->realm, api);
	api->_realm = NULL;
	
	return GGI_OK;
}



int
ggAttachAPI(struct gg_api *api, struct gg_stem *stem)
{
	struct gg_api_slot * slot;
	struct gg_api_change obs_data;
	int res;
	
	DPRINT_API("ggAttachAPI(api=%p, stem=%p)\n", api, stem);
	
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
			DPRINT_API("! api attach callback failed.\n");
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
	
	DPRINT_API("ggDetachAPI(api=%p, stem=%p)\n", api, stem);
	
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
	
	DPRINT_API("ggNewStem(realm=%p)\n", realm);
	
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
	
	DPRINT_API("ggDelStem(stem=%p)\n", stem);
	
	realm = stem->_realm;
	
	for(i = 0; i < stem->_api_num; i++)
		if (STEM_HAS_APIID(stem, i)) {
			api = ggGetAPIByID(realm, i);
			DPRINT_API("- detaching api \"%s\".\n", api->name);
			/* XXX: this may be a problem, since some
			   library may depend on one another, so
			   cleanup is expected to occur in a specific
			   order, (depth-first tranversal of the
			   dependency graph). A better solution would
			   be to iterate over the installed api, find
			   the first one with only one (or the least)
			   attachement count, uninstall it (it may
			   release reference to other api), then start
			   all over until no api are left.  Take
			   coercitive action if nothing changed in one
			   step.
			*/
			while(ggDetachAPI(api, stem));
		}
	
	/* At this point, no observer should be left, at least if they
	 * were installed by an api. */
	while((observer = GG_LIST_FIRST(&(stem->_api_change.observers)))) {
		DPRINT_API("! warning: deleting observer at %p.\n",observer);
		ggDelObserver(observer);
	}
	
	REMOVE_STEM(realm, stem);
	
	if(realm->_stem_finalize)
		realm->_stem_finalize(stem); /* OUT */
	
	free(stem);
}


void
ggDumpStem(struct gg_api *api, struct gg_stem *stem)
{
	int i;
	
	DPRINT_API("ggDumpStem(api=%p, stem=%p)\n", (void*)api, (void*)stem);
	if(api) {
		if(!STEM_HAS_API(stem,api)) {
			DPRINT_API("! api \"%s\" not attached to stem.\n",
				   api->name);
			return;
		}
		if(api->ops.dump == NULL) {
			DPRINT_API("! api \"%s\" does not have a dump call.\n",
				   api->name);
			return;
		}
		api->ops.dump(api, stem);
		return;
	}
	
	if(stem) {
		printf("stem %p, realm=%p\n",(void*)stem,(void*)stem->_realm);
		for(i=0; i<stem->_api_num; i++) {
			if (!stem->_api_slots[i]._attachcount)
				continue;
			FOREACH_API(stem->_realm, api) if(api->id == i) break;
			printf("   api \"%s\" id=%i, attached=%i, data=%p\n",
			       api->name, i, stem->_api_slots[i]._attachcount,
			       stem->_api_slots[i]._priv);
		}
		return;
	}
}

struct gg_observer *
ggObserve(struct gg_observable *observable,
	  ggfunc_observer_callback *cb,
	  void *arg)
{
	struct gg_observer * observer;
	
	DPRINT_API("ggObserve(observable=%p, callback=%p, arg=%p)\n", observable, cb, arg);
	
	if((observer = calloc(1, sizeof(*observer))) == NULL) {
		DPRINT_API("! can not alloc mem for observable.\n");
		return NULL;
	}
	
	observer->arg = arg;
	observer->cb = cb;
	GG_LIST_INSERT_HEAD(&(observable->observers), observer, _others);
	
	return observer;
}

void
ggTellObservers(struct gg_observable *observable, void *data)
{
	struct gg_observer *curr, *next;
	
	DPRINT_API("ggTellObservers(observable=%p, data=%p)\n", observable, data);
	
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
	
	DPRINT_API("ggDelObserver(observer=%p)\n", observer);
	
	GG_LIST_REMOVE(observer, _others);
	free(observer);
}


struct gg_observable *
ggGetObservable(struct gg_api * api, struct gg_stem * stem, int code)
{
	struct gg_observable * obs;
	
	DPRINT_API("ggGetObservable(api=%p, stem=%p, code=%i)\n", api, stem, code);
	
	if (api == NULL) {
		if (stem)
			switch(code) {
			case GG_OBSERVABLE_API_CHANGE:
				return &stem->_api_change;
			default:
				DPRINT("! unknown generic stem observable %i\n", code);
				return NULL;
			}
		
		switch(code) {
			/* generic observable goes there */
		default:
			DPRINT("! unknown generic observable %i\n", code);
		}
		return NULL;
	}
	
	if (api->ops.get_observable == NULL) {
		DPRINT("! api \"%s\" has no known observables.\n", api->name);
		return NULL;
	}
	
	if((obs = api->ops.get_observable(api, stem, code)) == NULL) {
		DPRINT("! no observable with code %i on api \"%s\".\n",
		       code, api->name);
	}
	return obs;
}
