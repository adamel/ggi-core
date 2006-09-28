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

#include <ggi/gg.h>
#include <ggi/gg-queue.h>

struct gg_stem;
struct gg_api;
struct gg_realm;

/*
**   [ ---------- HIDDEN ---------- ]
**   
**   marks the start of the structure part that is reserved to
**   internal management code. No code should ever need to access
**   these fields directly. As a visual clue, they are prefixed with
**   "_".  Of course, there are a few exceptions to this rule.  Some
**   fields are accessed through the provided macros, which make them
**   only partially internal.  Furthermore, there might be a few cases
**   when an API (or a module) wants to do a bit of introspection on
**   stems.  If an introspection pattern appears to be very useful, it
**   will be made into a set of macros or functions.
**
*/

/*
************************************************************************
**  Stem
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
	**  If non-zero, it means that the API was attached implicitly
	**  when the stem was allocated.  The value is the its rank.
	*/
	int    _order;

	/*
	**  Tell if this slot is used. This correspond to the number
	**  of times ggAttachAPI(thisstem, thisapi) as been called.
	**  If an API requires another to
	**  be present on a stem to operate correctly, it must
	**  call ggAttachAPI to increment this counter and prevent
	**  the API fom being detached too early.
	**  Of course, it must call ggDetachAPI as soon as the API is
	**  not required anymore.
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
	void                  *lock;
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	/*
	**  Array indexed by API id. This is should be considered as
	**  hidden to all. API implementations should use the provided
	**  macros to access API data.
	*/
	struct gg_api_slot     *_api_slots;
	/* Size of the array       */
	int                    _api_num;
	
	struct gg_publisher    _api_change;
	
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

#define STEM_API_PRIV(stem, api)        (stem->_api_slots[api->id]._priv)

/*
************************************************************************
**  Modules
************************************************************************
*/

/*
**  This structure represents an abstract module instance,
**  created by an API and installed on a stem.  A gg_module
**  structure is never allocated by libgg itself, but always
**  subclassed (in the C sense). APIs define their own
**  specific module structures that must wrap this one.
*/
struct gg_module {
	
	struct gg_api            *api;
	struct gg_stem           *stem;
	gg_scope                 scope;
	const char               *name;    /* canonical module name */
	const char               *version;
};


/*
**  This structure holds all information involved when opening
**  a module.  There are three different kinds of field: end
**  user parameters (module name and initialization
**  arguments), internal management fields set by libgg, and a
**  placeholder for the resulting module instance, set by the
**  module init function on success.
*/
struct gg_module_spec {
	
	/* requested by caller */
	const char      *name;
	const char      *argstr;
	void            *argptr;
	
	/* set by libgg before passing it to the API open function */
	struct gg_api   *api;  /* this API */
	struct gg_stem  *stem; /* the stem for which the module is
				  opended */
	void            *init; /* the init function to call */
	
	/* set by the api open hook on success */
	struct gg_module *result;
};


/*
************************************************************************
**  APIs
************************************************************************
*/


typedef int  (ggfunc_api_op_init)(struct gg_api *);
typedef void (ggfunc_api_op_exit)(struct gg_api *);
typedef int  (ggfunc_api_op_attach)(struct gg_api *, struct gg_stem *);
typedef void (ggfunc_api_op_detach)(struct gg_api *, struct gg_stem *);
typedef void (ggfunc_api_op_dump)(struct gg_api *, struct gg_stem *);
typedef const char* (ggfunc_api_op_env)(struct gg_api *, const char *);
typedef struct gg_publisher* (ggfunc_api_op_publisher)(struct gg_api *,
						       struct gg_stem *,
						       int);
typedef int (ggfunc_api_op_open)(struct gg_api *,
				 struct gg_module_spec *);
typedef int (ggfunc_api_op_close)(struct gg_api *, struct gg_module *);

/*
**  Notification of a change on the stem at the api level.
**  Any body can now when an API is attached/detached from a stem.
*/
#define GG_PUBLISHER_API_CHANGE 0
#define GG_NOTIFY_API_ATTACHED 0
#define GG_NOTIFY_API_DETACHED 1
struct gg_api_change {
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
	**  an error code.  This handler is responsible for allocating
	**  the private data structure accessible via STEM_API_PRIV,
	**  that will contain the state of this stem for this API.
	*/
	ggfunc_api_op_attach  *attach;
	
	/*
	**  Detach the API from a stem. Implementation guarantees
	**  that the API is actually attached. The handler is
	**  responsible for releasing resources, freeing memory
	**  used in STEM_API_PRIV.
	*/
	ggfunc_api_op_detach  *detach;
	
	/*
	**  Function to retreive api-specific environnement variables.
	*/
	ggfunc_api_op_env  *env;

	/*
	**  Function to retreive api-specific publishers.
	*/
	ggfunc_api_op_publisher *publisher;
	
	/*
	**  API specific debugging information.
	*/
	ggfunc_api_op_dump *dump;
	
	/*
	**  Function used when opening a new module. This function is
	**  expected to try to open the requested module by calling
	**  the spec.init function that has been located by libgg
	**  according to the API configuration. If the call succeeds,
	**  it must keep a reference to spec.scope to unref it later
	**  when the module is closed.
	*/
	ggfunc_api_op_open *open;
	
	/*
	**  Function used to close a module.  It must to free
	**  the gg_module.
	*/
	ggfunc_api_op_close *close;

};

#define GG_API_INIT(init) \
        { init, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL}

/*
**  Describe a software version.
*/
struct gg_version {
	unsigned char major;
	unsigned char minor;
	unsigned char release;
	unsigned char patchlevel;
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
	int             id;
	
	/*
	**  Canonical name for this API.  This is the name by
	**  which API can retreive each others, and it may also
	**  be used in configuration files.
	*/
	const char      *name;
	
	/*
	**  The version number of the api.
	*/
	struct gg_version  version;

        /*
	**  Standard api ops (see above). These ops must be filled
	**  by the implementation code after registration succeeded,
	**  and before being attached to any stem.
	*/
	struct gg_api_ops ops; 

	/*
	**  Debugging flags (avoid exporting the variable)
	*/
	uint32_t debug;

	/*
	**  Configuration handle.
	*/
	void *config;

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

#define GG_VERSION(a,b,c,d) {a,b,c,d}

#define GG_API(name, version, init) {	 \
	0,                                               \
	name,                                            \
	version,                                         \
        GG_API_INIT(init),                               \
	0,                                               \
        NULL,                                            \
	0,                                               \
	0,                                               \
	NULL,                                            \
	NULL,                                            \
	{ NULL, NULL }                                   \
}

/*
************************************************************************
**  Realms
************************************************************************
*/


/*
**  A realm is a central authority managing APIs and stems.  Like a
**  stem, an API can only be bound to one realm.  The idea was to
**  allow different APIs to be belong to different realms, so that
**  they become completely orthogonal.  This would also allow a realm
**  to use a specific allocator for extended stems with specific
**  application data or "statically" attached APIs.  Currently this is
**  completely transparent for the user and api writers. There is only
**  one realm internally.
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

#define GG_REALM_INITIALIZER(al, in, fi) {0,al,in,fi,NULL,{ NULL },{ NULL }}

/*
************************************************************************
**  API management functions
************************************************************************
*/

int ggInitAPI(struct gg_api *);

int ggExitAPI(struct gg_api *);

struct gg_api* ggGetAPIByName(const char *);

struct gg_stem* ggNewStem(struct gg_api *, ...);

void ggDelStem(struct gg_stem *);

int  ggAttach(struct gg_api *, struct gg_stem *);

int  ggDetach(struct gg_api *, struct gg_stem *);

struct gg_module * ggOpenModule(struct gg_api *, struct gg_stem *,
				const char *, const char *, void*);

void ggCloseModule(struct gg_module *);

/*
************************************************************************
**  Observers
************************************************************************
*/

/*
**  Observer pattern is used by APIs that want to inform potential
**  listeners (other APIs) that a specific event occured or to notify
**  a state change on the stem, without libraries depending strictly
**  on one another. For example, mode setting in libggi should be
**  observable.
**
**  The rule for the observer pattern is the observer callback should
**  **not** 'act' on the publisher or alter its state in a way that may
**  lead it to fire the event again.  In case this observer relation
**  between two libraries is not one-way, extra care should be taken
**  to ensure that no cycle occurs.
*/


/*
**  This function is used to retreive a particular publisher for a
**  stem.
**
**  Examples:
**
**  1) Retreive the publisher that tells when API are attached
**  or detached from a stem.
**
**  ggGetPublisher(NULL, this, GG_PUBLISHER_API_CHANGE);
**
**  2) Retreive the publisher that is triggered when the ggi mode is
**  changed on a visual.
**
**  ggGetPublisher(ggi_api, visual, GGI_PUBLISHER_MODE_CHANGE);
**
*/
struct gg_publisher *
ggGetPublisher(struct gg_api *, struct gg_stem *, int code);


/*
************************************************************************
**  Misc API functions
************************************************************************
*/

const char * ggGetEnv(struct gg_api *, const char *);

/*
**  Print the current stem state for debugging purpose.  This will
**  maybe not stay in the final API.  It avoids defining an API
**  function for debugging each lib separately.  If API is NULL,
**  It shows the libgg stem state.
*/
void ggDumpStem(struct gg_api *, struct gg_stem *);



#endif /* _GGI_GG_API_H */
