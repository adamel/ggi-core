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
	**  Tell if this slot is used. If an API requires another to
	**  be present on a stem to operate correctly, it must
	**  increment the use count to prevent this API from being
	**  detached.
	*/
	int    _ref;
	
	/*
	**  Private data added to the stem by the API. 
	*/
	void * _priv;
	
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
	
	struct gg_realm        *_realm;
	GG_LIST_ENTRY(gg_stem) _others;
};


/*
**  Macros to access API data on a stem.
*/

#define STEM_HAS_APIID(stem, id)  (stem->_api_num>id && stem->_api_slots[id]._ref != 0)
#define STEM_APIID_DATA(stem, id, cast)  ((cast)(stem->_api_slots[id]._priv))
#define STEM_REF_APIID(stem, id)   do{stem->_api_slots[id]._ref+=1;}while(0)
#define STEM_UNREF_APIID(stem, id) do{stem->_api_slots[id]._ref-=1;}while(0)

#define STEM_HAS_API(stem, api)         STEM_HAS_APIID(stem, api->id)
#define STEM_API_DATA(stem, api, cast)  STEM_APIID_DATA(stem, api->id, cast)
#define STEM_REF_API(stem, api)         STEM_REF_APIID(stem, api->id)
#define STEM_UNREF_API(stem, api)       STEM_UNREF_APIID(stem, api->id)


/*
************************************************************************
**  API definition
************************************************************************
*/

#define GG_API_CHANGE_GLOBAL     (1 << 31)
#define GG_API_CHANGE_ATTACHED   1 | GG_API_CHANGE_GLOBAL
#define GG_API_CHANGE_DETACHED   2 | GG_API_CHANGE_GLOBAL

typedef void (*ggfunc_api_op_exit_t)(struct gg_api *);
typedef int  (*ggfunc_api_op_attach_t)(struct gg_api *, struct gg_stem *);
typedef int  (*ggfunc_api_op_detach_t)(struct gg_api *, struct gg_stem *);
typedef void (*ggfunc_api_op_changed_t)(struct gg_api *, struct gg_stem *,
					struct gg_api *, unsigned int);

struct gg_api_ops {
	/* 
	**  Shut down the API infrastructure. When this function is
	**  called, implementation guarantees the API will not be
	**  attached to any stem, so only internal clean up is
	**  required.
	*/
	ggfunc_api_op_exit_t    exit;
	
	/* 
	**  Attach the API to a stem. Return GGI_OK on success or
	**  an error code.
	*/
	ggfunc_api_op_attach_t  attach;
	
	/*
	**  Detach the API from a stem. Implementation guarantees
	**  that the API is actually attached.
	*/
	ggfunc_api_op_detach_t  detach;
	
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
	*/
	ggfunc_api_op_changed_t changed;
};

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
	**  Canonical name for this API. This is the name by
	**  which API can retrieve each others, and it may also
	**  be used in configuration files.
	*/
	const char      * name;
	
	/*
	**  Size of api-specific data to put on a stem (slot->priv),
	**  when the api is attached to it.
	**/
	int alloc; 
	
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
	int _ref;
	
	/*
	**  Not yet clear when that is used.
	*/
	void                  * lock;
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	struct gg_realm      *_realm;
	GG_LIST_ENTRY(gg_api) _others;
};

/*
************************************************************************
**  Realm definition
************************************************************************
*/

typedef int  (*ggfunc_stem_init_t)(struct gg_stem*);
typedef void (*ggfunc_stem_finalize_t)(struct gg_stem*);

struct gg_realm {
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	/*  Monotonic API ids. */
	int _api_ids;
	
	/*  Size required for stem. */
	int                    _stem_alloc;
	ggfunc_stem_init_t     _stem_init;
	ggfunc_stem_finalize_t _stem_finalize;
	
	/*
	**  Not yet clear when that is used.
	*/
	void                  * lock;
	
	GG_LIST_HEAD(gg_stem_list, gg_stem) _stems;
	GG_LIST_HEAD(gg_api_list,  gg_api)  _apis;
};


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
**
**  @realm: the realm to initialise. Unless something very special
**          is done, this should be set to NULL to use the default
**          realm.
**  @stem_alloc: the extra space alloced for stem. usually 0;
**
**  @stem_init:  an optional initializer for new stem objects.
**               this function must return GGI_OK if init succeeded.
**
**  @stem_finalize: an optional finalizer for stems being freed.
*/
int ggInitRealm(struct gg_realm *realm,
		int stem_alloc,
		ggfunc_stem_init_t stem_init,
		ggfunc_stem_finalize_t stem_finalize);


struct gg_stem * ggNewStem(struct gg_realm *);

/*
**  Register a new API to the realm.
**
**  @name:  canonical name for this API. This name will not be copied, it
**          belongs to the library code, so do not change it afterwards.
**  @alloc: extra size alloced for this API.
**
**  return: the newly allocated api, or NULL, if an error occured.
*/
struct gg_api * ggNewAPI(struct gg_realm *, const char *, int);


/*
**  Retrieve an API by its canonical name.
**
**  @name:  canonical name of the API.
**
**  return: the api, or NULL if it is not registered.
*/
struct gg_api* ggGetAPI(struct gg_realm *, const char *);


/*
**  Helper to initialize an API.
*/
#define  ggInitAPI(api, al, ch, at, de, ex) do {   \
                api->alloc = al;                   \
		api->ops.exit = ex;                \
		api->ops.attach = at;              \
		api->ops.detach = de;              \
		api->ops.changed = ch;             \
         } while (0)


/* delete an API */
int  ggDelAPI(struct gg_api *, int);

int  ggAttachAPI(struct gg_api *, struct gg_stem *);

int  ggDetachAPI(struct gg_api *, struct gg_stem *);

void ggDelStem(struct gg_stem *);

/*  This might become ggPostAPIMessage()? or something like this...  */
void ggNotifyChange(struct gg_api *, struct gg_stem *, unsigned int);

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
