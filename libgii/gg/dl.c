/* $Id$
***************************************************************************

   LibGG - General Module loading code

   Copyright (C) 2004  Eric Faurot [eric.faurot@gmail.com]
   Copyright (C) 1998  MenTaLguY   [mentalg@geocities.com]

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

#include <ggi/gg-queue.h>
#include <ggi/internal/gg.h>
#include <ggi/internal/gg_debug.h>

#define	GG_SCOPE_CUSTOM 0
#define	GG_SCOPE_DYNOBJ 1

#define GG_SCOPE_HEADER \
        char *location; \
	int   type;     \
	int   usage;    \
	void *handle;   \
        GG_LIST_ENTRY(_gg_scope) entries;


struct _gg_scope {
	GG_SCOPE_HEADER
};

struct _gg_dynobj_scope {
	GG_SCOPE_HEADER
};

struct _gg_custom_scope {
	GG_SCOPE_HEADER
	
	ggfunc_scope_get  get;
	ggfunc_scope_del  del;
};

#define FOREACH_SCOPE(n) GG_LIST_FOREACH(n, &scopes, entries)
#define REMOVE_SCOPE(n)  GG_LIST_REMOVE(n, entries)
#define APPEND_SCOPE(n)  GG_LIST_INSERT_HEAD(&scopes, n, entries)

static GG_LIST_HEAD(scope_list, _gg_scope) scopes;

int _ggScopeInit(void) {
	GG_LIST_INIT(&scopes);
	return GGI_OK;
}

static struct _gg_scope *
_new_scope(int type, const char * location, void * handle) {
	struct _gg_scope   * res;
	
	switch(type) {
	case GG_SCOPE_DYNOBJ:
		res = calloc(1, sizeof(struct _gg_dynobj_scope));
		break;
	case GG_SCOPE_CUSTOM:
		res = calloc(1, sizeof(struct _gg_custom_scope));
		break;
	default:
		DPRINT_SCOPE("unknow scope type %i\n", type);
		return NULL;
	}
	if (res == NULL) {
		DPRINT_SCOPE("out of memory in _ggNewScope()\n");
		return NULL;
	}
	
	res->location  = strdup(location);
	
	if (res->location == NULL) {
		DPRINT_SCOPE("out of memory in _ggNewScope()\n");
		free(res);
		return NULL;
	}
	res->type   = type;
	res->usage  = 0;
	res->handle = handle;
	APPEND_SCOPE(res);
	return res;
}

gg_scope ggGetScope(const char *location) {
	struct _gg_scope   * scope;
	void * ret;
	
	DPRINT_SCOPE("ggGetScope(\"%s\")\n", location);
	
	/* See if it is already there */
	
	FOREACH_SCOPE(scope) {
		if (strcmp(scope->location, location) == 0) {
			DPRINT_SCOPE("bundle \"%s\") already loaded\n", location);
			goto ok;
		}
	}
	
	/* Fallback to system dl */
	
	ret = GGOPENLIB(location);
	/*
	** NOTE: GGOPENLIBGLOBAL is never used.
	*/
	if (ret == NULL) {
		const char *err = GGDLERROR();
		if (err != NULL) {
			DPRINT_SCOPE("unable to open lib: %s\n", err);
		}
		return NULL;
	}
	
	DPRINT_SCOPE("new scope \"%s\" from library\n", location);
	scope = _new_scope(GG_SCOPE_DYNOBJ, location, ret);
	if (scope) goto ok;
	
	GGCLOSELIB(ret);
	
	/* Failed */
	
	return NULL;
	
ok:
	if(scope) scope->usage++;
	return (gg_scope)scope;
}


void ggDelScope(gg_scope scope) {
	struct _gg_scope *s = (struct _gg_scope *)scope;
	if(--s->usage == 0) {
		switch(s->type) {
		case GG_SCOPE_DYNOBJ:
			GGCLOSELIB(s->handle);
			break;
		case GG_SCOPE_CUSTOM:
			if (((struct _gg_custom_scope *)s)->del)
			    ((struct _gg_custom_scope *)s)->del(s->handle);
			break;
		default:
			break;
		}
		REMOVE_SCOPE(s);
		free(s->location);
		free(s);
	}
}



void * ggFromScope(gg_scope scope, const char *symbol) {
	struct _gg_scope *s = (struct _gg_scope *)scope;
	
	switch(s->type) {
	case GG_SCOPE_DYNOBJ:
		return GGGETSYM(s->handle, symbol);
	case GG_SCOPE_CUSTOM:
		return ((struct _gg_custom_scope *)s)->get(s->handle, symbol);
	default:
		break;
	}
	return NULL;
}

gg_scope ggNewScope(const char * location, void * handle,
		    ggfunc_scope_get get, ggfunc_scope_del del) {
	struct _gg_custom_scope   * scope;
	
	DPRINT_SCOPE("ggNewScope(\"%s\", %p, %p, %p)\n", location, handle, get, del);
	
	/* See if it is already there */
	
	FOREACH_SCOPE((struct _gg_scope*)scope) {
		if (strcmp(scope->location, location) == 0) {
			DPRINT_SCOPE("scope \"%s\" exists\n", location);
			return NULL;
		}
	}
	
	if((scope = _new_scope(GG_SCOPE_CUSTOM, location, handle)) == NULL) {
		return NULL;
	}
	scope->get = del;
	scope->del = del;
	scope->usage++;
	return scope;
}
