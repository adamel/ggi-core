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

typedef struct gg_stem  * gg_stem_t;
typedef struct gg_api   * gg_api_t;
typedef struct gg_realm * gg_realm_t;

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
	**  Tell if this slot is used. If an API requires
	**  another to be present, it must increment the
	**  use count to prevent this API from being detached.
	*/
	int usage;
	
	/*
	**  Private data added to the stem by the API. 
	*/
	void * priv;
	
};

/*
**  This could also be gg_monad, gg_atom, gg_particle.  It is an empty
**  object on which apis are attached to give them a specific
**  behavior.
*/
struct gg_stem {
	
	/* not too public */
	
	/*
	** Array indexed by API id. Use the provided macros to access
	** api data.
	*/
	struct gg_api_slot * api_slots;
	/* Size of the array       */
	int                  api_num;
	
	/* very private */
	
	gg_realm_t             realm;
	GG_LIST_ENTRY(gg_stem) others;
};


#define HAS_APIID(s, id)  ((s->api_num > id) && (s->api_slots[id].usage != 0))
#define PRIV_APIID(s, id) (s->api_slots[id].priv)

#define HAS_API(s, api)  HAS_APIID(s, api->id)
#define PRIV_API(s, api) PRIV_APIID(s, api->id)

typedef unsigned int gg_change_code_t;

#define GG_API_CHANGE_GLOBAL     (1 << 31)
#define GG_API_CHANGE_ATTACHED   1 | GG_API_CHANGE_GLOBAL
#define GG_API_CHANGE_DETACHED   2 | GG_API_CHANGE_GLOBAL

typedef void (*ggfunc_api_op_exit_t)(gg_api_t);
typedef int  (*ggfunc_api_op_attach_t)(gg_api_t, gg_stem_t);
typedef int  (*ggfunc_api_op_detach_t)(gg_api_t, gg_stem_t);
typedef void (*ggfunc_api_op_changed_t)(gg_api_t, gg_stem_t,
					gg_api_t, gg_change_code_t);

struct gg_api_ops {
	/* 
	** Shut down the API infrastructure. When this function
	** is called the API will not be attached to any stem,
	** so only internal clean up is required.
	*/
	ggfunc_api_op_exit_t    exit;

	/* Attach the API to a stem         */
	ggfunc_api_op_attach_t  attach;
	
	/* Detach the API from a stem         */
	ggfunc_api_op_detach_t  detach;
	
	/*
	** Notification of a change on the stem at the api level. The
	** approach chosen is to give to notify the api when something
	** changed on a stem by calling the function for the target
	** API, with the stem, the origin API and a change code. If
	** the target cares, it means it "knows" the origin API, so it
	** will be able to recognize it (by address or name). It
	** checks the 'well-known' change code to take action.  The
	** change code is defined per API, except for global change
	** codes, that belongs to libgg and that are used as
	** administrative codes. Additionnal change argument, if
	** needed, are implicitly found in the source target private
	** data.
	*/
	ggfunc_api_op_changed_t changed;
};

/*
** This defines an api that can be attached to a stem.
** This could also be called gg_domain, gg_interface...
*/
struct gg_api {
	
	/* very public */
	
	/* Id of this API in the realm. */
	int               id;
	/* Canonical name for this API. */
	const char      * name;
	
	/* not too public */
	
	/* Size of api data to put on a stem (slot->priv). */
	int alloc; 
	
	/*
	** Number of stems on which this API is attached. Unlesss forced,
	** the API will not be deleted until no stem uses it
	*/
	int usage;
	
	/* standard api ops (see above) */
	struct gg_api_ops ops; 
	
	/* *** very private *** */
	
	gg_realm_t            realm;
	GG_LIST_ENTRY(gg_api) others;
	
};

/*
 * This is the root of it all...
 */

typedef int (*ggfunc_stem_init_t)(gg_stem_t);
typedef void (*ggfunc_stem_finalize_t)(gg_stem_t);

struct gg_realm {
	
	/* very private */
	
	/* Monotonic API ids. */
	int api_ids;
	
	/* Size required for stem. */
	int stem_alloc;
	ggfunc_stem_init_t stem_init;
	ggfunc_stem_finalize_t stem_finalize;
	
	GG_LIST_HEAD(gg_stem_list, gg_stem) stems;
	GG_LIST_HEAD(gg_api_list,  gg_api)  apis;
	
};


/*
************************************************************************
**  Realm functions
************************************************************************
*/

/*
** Realm initialisation. use NULL to get the default libgg realm.
** For conveniency, the realm object may become hidden in the standard
** API. In this case the following functions would not take the realm
** parameter, and additional functions would be provided when the
** realm is not the default.
**
** @realm: the realm to initialise. Unless something very special
**         is done, this should be set to NULL to use the default
**         realm.
** @stem_alloc: the extra space alloced for stem. usually 0;
**
** @stem_init:  an optional initializer for new stem objects.
**              this function must return GGI_OK if init succeeded.
**
** @stem_finalize: an optional finalizer for stems being freed.
*/
int ggInitRealm(gg_realm_t realm,
		int stem_alloc,
		ggfunc_stem_init_t stem_init,
		ggfunc_stem_finalize_t stem_finalize);


gg_stem_t ggNewStem(gg_realm_t realm);

/*
** Register a new API to the realm.
**
** @name:  canonical name for this API. This name will not be copied, it
**         belongs to the library code, so do not change it afterwards.
** @alloc: extra size alloced for this API.
**
** return: the newly allocated api, or NULL, if an error occured.
*/
gg_api_t ggNewAPI(gg_realm_t realm, const char *name, int alloc);

/*
** Retrieve an new API by its canonical name.
**
** @name:  canonical name of the API.
**
** return: the api, or NULL if it is not registered.
**
*/
gg_api_t ggGetAPI(gg_realm_t realm, const char *name);


/*
************************************************************************
**  APIs functions
************************************************************************
*/


#define  ggInitAPI(api, al, ch, at, de, ex) do {   \
                api->alloc = al;                   \
		api->ops.exit = ex;                \
		api->ops.attach = at;              \
		api->ops.detach = de;              \
		api->ops.changed = ch;             \
         } while (0)


int ggDelAPI(gg_api_t api, int force);

int ggAttachAPI(gg_api_t api, gg_stem_t stem);
int ggDetachAPI(gg_api_t api, gg_stem_t stem);

void ggNotifyChange(gg_api_t api, gg_stem_t stem, gg_change_code_t code);

/*
************************************************************************
**  Stem functions
************************************************************************
*/

void ggDelStem(gg_stem_t stem);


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
