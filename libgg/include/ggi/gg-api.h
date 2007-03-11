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
	**  
	*/
	struct gg_channel *channel;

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

#define GG_STEM_API_CHANNEL(s, a) ((s)->_api_slots[(a)->id].channel)

/*
**  This could also be gg_monad, gg_atom, gg_particle.  It is an empty
**  object on which apis are attached to give them a specific
**  behavior.
*/
struct gg_stem {
	/*
	**  
	*/
	struct gg_channel *channel;
	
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
	
	struct gg_realm        *_realm;
	GG_LIST_ENTRY(gg_stem) _others;
};

/*
**  Notification of a change on the stem at the api level.
**  Anybody can know when an API is attached/detached from a stem.
*/
#define GG_OBSERVE_API_ATTACHED 0
#define GG_OBSERVE_API_DETACHED 1
struct gg_api_change {
	struct gg_api  *api;
	struct gg_stem *stem;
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
 * A module is a pluggable piece of code.
 */
struct gg_module {
	/* 
	 * An API will define several classes of module to be used in
	 * different context.  This value can be used to typecast
	 * gg_module and gg_instance into more specialzed structures.
	 * It is also used by the internal API implementation to known
	 * what to do when a new instance is created.
	 */
	int class;
	
	const char *name; /* canonical module name */
	const char *version;  /* should it be an int? */
	
	/*
	  XXX do we need these?
	ggfunc_module_init *init;
	ggfunc_module_exit *exit;
	*/
	
	/* NULL or set to the correct api */
	struct gg_api *api;
	
	/* set by libgg when it opens the module for the first time. */
	int usecount;
	struct gg_scope *scope;
	/* other opened modules in this api */
	GG_LIST_ENTRY(gg_module) modules;
};


#define GG_MODULE_INIT(cls, name, version) \
        { cls, name, version, NULL, 0, NULL, {NULL, NULL} }

/*
 * This structure represents an abstract module instance, created by
 * an API and installed on a stem.  A gg_instance structure is
 * allocated by libgg based on the , but always subclassed (in the C
 * sense). APIs define their own specific instantatable structures
 * that must wrap this one.
 */
struct gg_instance {
	struct gg_module *module;	
	struct gg_channel *channel;
	struct gg_stem *stem;
};

#if 0
/*
 * This structure holds all information involved when opening
 * a module.  There are three different kinds of field: end
 * user parameters (module name and initialization
 * arguments), internal management fields set by libgg, and a
 * placeholder for the resulting module instance, set by the
 * module init function on success.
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
#endif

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

typedef int (ggfunc_api_op_open)(struct gg_api *,
				 struct gg_module *,
				 struct gg_stem *,
				 const char *,
				 void *,
				 struct gg_instance **);
typedef int (ggfunc_api_op_close)(struct gg_api *,
				  struct gg_instance *);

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

#define GG_API_INIT(init) { init, NULL, NULL, NULL, NULL, NULL, NULL, NULL }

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
	**
	*/
	struct gg_channel *channel;	
	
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
	struct gg_config *config;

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
	
	/* list of opened modules */
	GG_LIST_HEAD(, gg_module) modules;
	
	/*  [ ---------- HIDDEN ---------- ]  */
	
	struct gg_realm      *_realm;
	GG_LIST_ENTRY(gg_api) _others;
};

#define GG_VERSION(a,b,c,d) {a,b,c,d}

#define GG_API(name, version, init) {	 \
	0,                                               \
	name,                                            \
	version,                                         \
        NULL,                                            \
        GG_API_INIT(init),                               \
	0,                                               \
        NULL,                                            \
	0,                                               \
	0,                                               \
	NULL,                                            \
	{  NULL },                                       \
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

GGAPIFUNC int ggInitAPI(struct gg_api *);

GGAPIFUNC int ggExitAPI(struct gg_api *);

GGAPIFUNC struct gg_api* ggGetAPIByName(const char *);

GGAPIFUNC struct gg_stem* ggNewStem(struct gg_api *, ...);

GGAPIFUNC void ggDelStem(struct gg_stem *);

GGAPIFUNC int ggAttach(struct gg_api *, struct gg_stem *);

GGAPIFUNC int ggDetach(struct gg_api *, struct gg_stem *);

GGAPIFUNC struct gg_module * ggOpenModule(struct gg_api *, const char *);

GGAPIFUNC void ggCloseModule(struct gg_module *);

GGAPIFUNC struct gg_instance * ggCreateModuleInstance(struct gg_api *api,
						      struct gg_stem *stem,
						      const char *name,
						      const char *argstr,
						      void* argptr);

GGAPIFUNC void ggDelInstance(struct gg_instance *);

/*
************************************************************************
**  Misc API functions
************************************************************************
*/

GGAPIFUNC const char * ggGetEnv(struct gg_api *, const char *);

/*
**  Print the current stem state for debugging purpose.  This will
**  maybe not stay in the final API.  It avoids defining an API
**  function for debugging each lib separately.  If API is NULL,
**  It shows the libgg stem state.
*/
GGAPIFUNC void ggDumpStem(struct gg_api *, struct gg_stem *);



#endif /* _GGI_GG_API_H */
