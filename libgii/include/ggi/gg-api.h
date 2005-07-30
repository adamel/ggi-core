/* $Id$
***************************************************************************

   LibGG - API infrastructure header file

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

#ifndef _GGI_GG_API_H
#define _GGI_GG_API_H

#include <ggi/gg-queue.h>

struct gg_stem;
struct gg_api;
struct gg_realm;

/*
**   [ ---------- HIDDEN ---------- ]
**   
**   marks the start of the structure part that is reserved to internal
**   management code. No code should ever need to access these fields
**   directly. As a visual clue, they are prefixed with _.
*/

/*
************************************************************************
**  Observer pattern
************************************************************************
*/

/*
**  Observer pattern is used by API that want to inform potential
**  listeners (other API) that a specific event occured or to notify a
**  state change on the stem, without libraries depending strictly on
**  one another. For example, mode setting in libggi should be
**  observable.
**
**  The rule for the observer pattern is the observer callback should
**  'act' on the observable or alter its state in a way that may lead
**  it to fire the event again.  In case this observer relation
**  between two libraries is not one-way, extra care should be taken
**  to ensure that no cycle occurs.
*/

/*
**  return non zero to delete this observer form the callback.
*/
typedef int (ggfunc_observer_callback)(void *arg, void *data);

struct gg_observer {
	ggfunc_observer_callback   *cb;
	void                       *arg;
	GG_LIST_ENTRY(gg_observer) _others;
};

/*
**  Something on which observers can be registered.
*/
struct gg_observable {
	GG_LIST_HEAD(gg_observer_list,  gg_observer)  observers;
};

struct gg_observer *
ggObserve(struct gg_observable *, ggfunc_observer_callback *, void *);


/*
**  Do not use this from within the callback. return non-zero instead.
*/
void
ggDelObserver(struct gg_observer *);

/*
**  pass data to all observers.
*/
void
ggTellObservers(struct gg_observable *, void *);

/*
**  This function is used to retreive a particular observable for a
**  stem.
**
**  Examples:
**
**  1) Retreive the observable that tells when API are attached
**  or detached from a stem.
**
**  ggGetObservable(NULL, this, GG_OBSERVABLE_API_CHANGE);
**
**  2) Retreive the observable that is triggered when the ggi mode is
**  changed on a visual.
**
**  ggGetObservable(ggi_api, visual, GGI_OBSERVABLE_MODE_CHANGE);
**
*/
struct gg_observable *
ggGetObservable(struct gg_api *, struct gg_stem *, int code);


/*
************************************************************************
**  Stem definition
************************************************************************
*/

/*
**  This structure holds the relevant information regarding the link
**  between an API and a stem.  (mental note for later: An
**  implementation can be provided to a stem by various
**  'modules'. Modules are responsible for filling the API structure.
**  So the complete implementation is actually provided by a stack of
**  modules, known by their canonical name and activated by a hook
**  function.)
*/
struct gg_api_slot {
	/*
	**  Tell if this slot is used. This correspond to the number
	**  of times ggAttachAPI(thisstem, thisapi) as been called.
	**  If an API requires another to
	**  be present on a stem to operate correctly, it must
	**  increment the use count to prevent this API from being
	**  detached (this is done by calling ggAttachAPI)
	*/
	int    _attachcount;
	
	/*
	**  Private data added to the stem by the API. 
	*/
	void * _priv;
	
	/*
	**  List of modules bound to this stem for that API
	*/
	GG_LIST_HEAD(gg_module_list,  gg_module_bind)  _modules;
};

/*
**  This could also be gg_monad, gg_atom, gg_particle.  It is an empty
**  object on which apis are attached to give them a specific
**  behavior.
*/
struct gg_stem {
	
	/*
	**  Not yet clear when that is used.
	*/
	void                  * lock;
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	/*
	**  Array indexed by API id. This is should be considered as
	**  hidden to all. API implementations should use the provided
	**  macros to access API data.
	*/
	struct gg_api_slot    *_api_slots;
	/* Size of the array       */
	int                    _api_num;
	
	struct gg_observable   _api_change;
	
	struct gg_realm        *_realm;
	GG_LIST_ENTRY(gg_stem) _others;
};


/*
**  Macros to access API data on a stem.
*/

#define STEM_HAS_APIID(stem, id)  \
       (stem->_api_num>id && stem->_api_slots[id]._attachcount != 0)
#define STEM_APIID_DATA(stem, id, cast) ((cast)(stem->_api_slots[id]._priv))

#define STEM_HAS_API(stem, api)         STEM_HAS_APIID(stem, api->id)
#define STEM_API_DATA(stem, api, cast)  STEM_APIID_DATA(stem, api->id, cast)

/*
************************************************************************
**  API definition
************************************************************************
*/

typedef int  (ggfunc_api_op_init)(struct gg_api *);
typedef void (ggfunc_api_op_exit)(struct gg_api *);
typedef int  (ggfunc_api_op_attach)(struct gg_api *, struct gg_stem *);
typedef int  (ggfunc_api_op_detach)(struct gg_api *, struct gg_stem *);
typedef void (ggfunc_api_op_dump)(struct gg_api *, struct gg_stem *);
typedef struct gg_observable* (ggfunc_api_op_get_observable)(struct gg_api *,
							     struct gg_stem *,
							     int);

#define GG_OBSERVABLE_API_CHANGE 0
struct gg_api_change {
#define GG_API_ATTACHED 0
#define GG_API_DETACHED 1
	int            code;
	struct gg_api  *api;
	struct gg_stem *stem;
};

struct gg_api_ops {
	/*
	**  Initialize the API the first time it is used.
	**  Non-zero return values are considered an error,
	**  so the API will not be installed on the realm.
	**  In this case, the exit function will not be called,
	**  so all cleanup must be done in init before returning
	**  the error.
	*/
	ggfunc_api_op_init    *init;
	
	/* 
	**  Shut down the API infrastructure. When this function is
	**  called, implementation guarantees the API will not be
	**  attached to any stem, so only internal clean up is
	**  required.
	*/
	ggfunc_api_op_exit    *exit;
	
	/* 
	**  Attach the API to a stem. Return GGI_OK on success or
	**  an error code.  When this handler is called, space for
	**  stem private data (slot->_priv) is already alloc'ed if
	**  api->alloc is not 0.
	*/
	ggfunc_api_op_attach  *attach;
	
	/*
	**  Detach the API from a stem. Implementation guarantees
	**  that the API is actually attached. Stem private data
	**  will be freed if not NULL, so the handler does not need
	**  to free it; if it does, it must set the pointer to NULL.
	*/
	ggfunc_api_op_detach  *detach;
	
	/*
	**  Function to retreive api-specific observables.
	*/
	ggfunc_api_op_get_observable *get_observable;
	
	/*
	**  API specific debugging information.
	*/
	ggfunc_api_op_dump *dump;
	
	/*
	**  Notification of a change on the stem at the api level. The
	**  approach chosen is to notify all api when something
	**  changed on a stem by calling the function for all API,
	**  with the stem, the origin API and a change code. If the
	**  target cares, it means it "knows" the origin API, so it
	**  will be able to recognize it (by address or name). It then
	**  checks the 'well-known' (by API design) change code to
	**  take action.  The change code is defined per API, except
	**  for global change codes, that belongs to libgg and that
	**  are used as administrative codes. Additionnal change
	**  argument, if needed, are implicitly found in the source
	**  API private data.
	**  
	**  New idea: provide an additionnal opaque (void*) parameter
	**  to carry simple values (strings?) that other libs can use
	**  without having to know the other api internals at compile
	**  time. It can serve as a simple communication channel
	**  between API that are not tightly coupled.
	**
	**  UPDATE: use getObservable(NULL, stem, "apiChange");
	**  and register a new observer to be notifed when APIs
	**  are attached/detached.
	*/
	/*
	  ggfunc_api_op_changed *changed;
	*/
};
#define GG_API_OPS(in, ex, at, de, obs, dump)  { in, ex, at, de, obs, dump }

/*
**  Describe a software version.
*/
struct gg_version {
	unsigned char major;
	unsigned char minor;
	unsigned char release;
	unsigned char patchlevel;
};

#define GG_API_VERSION(ma,mi,re,pl) { ma, mi, re, pl }

/*
**  This defines an api that can be attached to a stem.
**  It could also be called gg_domain, gg_interface...
*/
struct gg_api {
	
	/* 
	**  Id of this API in the realm.  This id is given by the
	**  realm at registration time.  Anybody can read it but they
	**  must not be changed.
	*/
	int               id;
	
	/*
	**  Canonical name for this API.  This is the name by
	**  which API can retreive each others, and it may also
	**  be used in configuration files.
	*/
	const char      * name;
	
	/*
	**  The version number of the api.
	*/
	struct gg_version  version;
	
	/*
	**  Size of api-specific data to put on a stem (slot->priv),
	**  when the api is attached to it.
	**/
	unsigned int alloc; 
	
        /*
	**  Standard api ops (see above). These ops must be filled
	**  by the implementation code after registration succeeded,
	**  and before being attached to any stem.
	*/
	struct gg_api_ops ops; 
	
	/*
	**  Number of stems on which this API is currently
	**  attached. Unlesss forced, the API will not be deleted
	**  until no stem uses it.
	*/
	int _stemcount;
	
	/*
	**  Number of time this API has been registered. (e.g. ggiInit())
	*/
	int _initcount;
	
	/*
	**  Not yet clear when that is used.
	*/
	void                  * lock;
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	struct gg_realm      *_realm;
	GG_LIST_ENTRY(gg_api) _others;
};

#define GG_API_INITIALIZER(name, version, alloc, ops) {                       \
	0, name, version, alloc, ops, 0, 0, NULL, NULL, { NULL, NULL }        \
}

/*
************************************************************************
**  Realm definition
************************************************************************
*/

typedef int  (ggfunc_stem_init)(struct gg_stem*);
typedef void (ggfunc_stem_finalize)(struct gg_stem*);

struct gg_realm {
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	/*  Monotonic API ids. */
	int _api_ids;
	
	/*  Size required for stem. */
	unsigned int          _stem_alloc;
	ggfunc_stem_init     *_stem_init;
	ggfunc_stem_finalize *_stem_finalize;
	
	/*
	**  Not yet clear when that is used.
	*/
	void                  * lock;
	
	GG_LIST_HEAD(gg_stem_list, gg_stem) _stems;
	GG_LIST_HEAD(gg_api_list,  gg_api)  _apis;
};

#define GG_REALM_INITIALIZER(al, in, fi) {0,al,in,NULL,{ NULL },{ NULL }}

/*
************************************************************************
**  Functions
************************************************************************
*/

/*
**  Realm initialisation. use NULL to get the default libgg realm.
**  For conveniency, the realm object may become hidden in the standard
**  API. In this case the following functions would not take the realm
**  parameter, and additional functions would be provided when the
**  realm is not the default.
*/
int ggInstallRealm(struct gg_realm *realm);

/*
**  Register a new API to the realm.
**
**  @realm: the realm on which this api is installed.
**  @api: the api structure. It must be correctly initialized.
**
**  returns:
**  - GGI_EBUSY if the API is already installed on another realm,
**    or if another API with the same name is already installed
**  - >= 0, API has been successfully installed on the realm, and
**  the number of precedent attachments is returned. 0 means first
**  time.
**
**  Code that successfully calls ggInitAPI on an API is responsible
**  for calling ggExitAPI "symetrically" later.
*/
int ggInitAPI(struct gg_realm *, struct gg_api *);

/*
**  Remove the API from the realm it is registered on.
**
**  returns: 
**  - GGI_ENOTALLOC if the API is not installed on a realm
**  - GGI_EBUSY is the API must really shutdown, but is still attached
**    on one or more stems.
**  - >= 0, the number of time this API is still installed on the
**  realm. 0 means the API can be safely shutdown.
*/
int ggExitAPI(struct gg_api *);

/*
**  Retrieve an API by its canonical name.
**
**  @name:  canonical name of the API.
**
**  return: the api, or NULL if it is not registered.
*/
struct gg_api* ggGetAPIByName(struct gg_realm*, const char *);

/*
**  Retrieve an API by its id.
*/
struct gg_api* ggGetAPIByID(struct gg_realm*, int id);


/*
**  Create a new stem object from the given realm.
*/
struct gg_stem* ggNewStem(struct gg_realm *);

/*
**  Delete an stem. This will detach all API attached to it.
*/
void ggDelStem(struct gg_stem *);

/*
**  Attach the API to a stem.
**  return the number of times this API has already been attached
**  0 means first time.
**
**  Code that successfully calls ggAttachPI on an stem is responsible
**  for calling ggDetachAPI "symetrically" later.
*/
int  ggAttachAPI(struct gg_api *, struct gg_stem *);

/*
**  Detach the API from the stem.
**  Return the number of times this API is still attached.
*/
int  ggDetachAPI(struct gg_api *, struct gg_stem *);


/*
**  Print the current stem state for debugging purpose.  This will
**  maybe not stay in the final API.  It avoids defining an API
**  function for debugging each lib separately.  If API is NULL,
**  It shows the libgg stem state.
*/
void ggDumpStem(struct gg_api *, struct gg_stem *);

/*
************************************************************************
**  Modules
************************************************************************
*/

/*
  Just a few notes at the moment.
  
  A module is a piece of code that:

  - is known by a canonical name
  - has one (or more?) hook function that is found as a symbol
    in a scope. This function is used to 'init' the module.
  - is related to an API, so it applies can apply to stems...
  
  The configuration is where mappings between canonical names and
  locations are specified.
  
  A module can provide implementation (or part of it) to an api
  attached on a stem.
  
  A generic bind function signature:
  
  int bindModule(void * thing,
                 const char * featureCanonicalName,
		 const char * argString,
		 void * argPointer);
		 
*/


#endif /* _GGI_GG_API_H */
