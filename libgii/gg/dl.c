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

/*
**
** PUBLIC API
**
** This should go into include/ggi/gg.h when the new API will be exposed.
**
*/

typedef void * gg_bundle;

struct gg_symbol {
	const char * name;
	void *       addr;
};

/* GGAPIFUNC */
int  ggAddSymtable(const char * name, struct gg_symbol * symbols);
/* GGAPIFUNC */
void ggDelSymtable(const char * name);

/* GGAPIFUNC */
gg_bundle ggOpenBundle(const char *location);
/* GGAPIFUNC */
void      ggCloseBundle(gg_bundle bundle);
/* GGAPIFUNC */
void *    ggSearchBundle(gg_bundle bundle, const char * symbol);

/*
** End of PUBLIC API
*/

typedef enum {
	GG_BUNDLE_DYNAMIC,
	GG_BUNDLE_BUILTIN
} gg_bundle_type_t;



static GG_LIST_HEAD(symtable_list, _gg_symtable) symtables;

struct _gg_symtable {
	const char       * name;
	struct gg_symbol * symbols;
	int                usage;
	GG_LIST_ENTRY(_gg_symtable) entries;
};

static GG_LIST_HEAD(bundle_list, _gg_bundle) bundles;

struct _gg_bundle {
	char              * name;  /* bundle location    */
	gg_bundle_type_t    type;  /* GG_BUNDLE_DYNAMIC or GG_BUNDLE_BUILTIN */
	int                 usage; /* reference counting */
	void  *             hand;  /* underlying objects */
	GG_LIST_ENTRY(_gg_bundle) entries;
};

#define FOREACH_BUNDLE(n) GG_LIST_FOREACH(n, &bundles, entries)
#define REMOVE_BUNDLE(n)  GG_LIST_REMOVE(n, entries)
#define APPEND_BUNDLE(n)  GG_LIST_INSERT_HEAD(&bundles, n, entries)

#define FOREACH_SYMTABLE(n) GG_LIST_FOREACH(n, &symtables, entries)
#define REMOVE_SYMTABLE(n)  GG_LIST_REMOVE(n, entries)
#define APPEND_SYMTABLE(n)  GG_LIST_INSERT_HEAD(&symtables, n, entries)


int _ggBundleInit(void) {
	GG_LIST_INIT(&bundles);
	GG_LIST_INIT(&symtables);
	return 0;
}

/*
** Symbol tables
*/

int ggAddSymtable(const char * name, struct gg_symbol * symbols) {
	struct _gg_symtable * n;
	
	FOREACH_SYMTABLE(n) {
		if (!strcmp(n->name, name)) {
			DPRINT_BNDL("symtable '%s' already registered\n",name);
			return GGI_EBUSY;
		}
	}
	
	n = malloc(sizeof(*n));
	if (n == NULL) {
		DPRINT_BNDL("out of memory in _ggSymtable()\n");
		return GGI_ENOMEM;
	}
	
	n->name    = name;
	n->symbols = symbols;
	n->usage   = 0;
	
	APPEND_SYMTABLE(n);
	
	return GGI_OK;
}

void ggDelSymtable(const char * name) {
	struct _gg_symtable * n;
	
	FOREACH_SYMTABLE(n) {
		if (!strcmp(n->name, name)) {
			if (n->usage) {
				DPRINT_BNDL("symtable '%s' usecount is %i\n",
					    name,
					    n->usage);
				return;
			}
			REMOVE_SYMTABLE(n);
			free(n);
			return;
		}
	}
	
	DPRINT_BNDL("symtable '%s' not registered\n", name);
}


static
void * _ggSearchSymtable(const struct _gg_symtable * symtable, const char * symbol) {
	struct gg_symbol * res;
	
	res = symtable->symbols;
	while(res->name) {
		if(!strcmp(res->name, symbol))
			return res->addr;
		res++;
	}
	
	return NULL;
}

/*
** Bundles
*/

static void _incUsage (struct _gg_bundle *bundle) {
	
	bundle->usage += 1;
	
	switch(bundle->type) {
	case GG_BUNDLE_DYNAMIC:
		break;
	case GG_BUNDLE_BUILTIN:
		((struct _gg_symtable *)(bundle->hand))->usage += 1;
	default:
		break;
	}
}

static void _decUsage (struct _gg_bundle *bundle) {
	
	bundle->usage -= 1;
	
	switch(bundle->type) {
	case GG_BUNDLE_DYNAMIC:
		break;
	case GG_BUNDLE_BUILTIN:
		((struct _gg_symtable *)(bundle->hand))->usage -= 1;
	default:
		break;
	}
}

static struct _gg_bundle * _ggNewBundle(gg_bundle_type_t type,
					const char * location, void * hand) {
	struct _gg_bundle   * res;
	
	res = malloc(sizeof(*res));
	
	if (res == NULL) {
		DPRINT_BNDL("out of memory in _ggNewBundle()\n");
		return NULL;
	}
	
	res->name  = strdup(location);
	
	if (res->name == NULL) {
		DPRINT_BNDL("out of memory in _ggNewBundle()\n");
		free(res);
		return NULL;
	}
	
	res->type  = type;
	res->usage = 0;
	res->hand  = hand;
	
	APPEND_BUNDLE(res);
	
	return res;
}

gg_bundle ggOpenBundle(const char *location) {
	struct _gg_bundle   * bundle;
	struct _gg_symtable * symtable;
	void * ret;
	
	DPRINT_BNDL("ggGetBundle(\"%s\")\n", location);
	
	/* See if it is already there */
	
	FOREACH_BUNDLE(bundle) {
		if (strcmp(bundle->name, location) == 0) {
			DPRINT_BNDL("bundle \"%s\") already loaded\n", location);
			goto ok;
		}
	}
	
	/* Try builtins */
	
	FOREACH_SYMTABLE(symtable)
		if (!strcmp(symtable->name, location)) {
			DPRINT_BNDL("new bundle \"%s\" from symtable \"%s\"\n",
				    location, symtable->name);
			bundle = _ggNewBundle(GG_BUNDLE_BUILTIN, location, symtable);
			goto ok;
		}
	
	/* Fallback to system dl */
	
	ret = GGOPENLIB(location);
	/*
	** NOTE: GGOPENLIBGLOBAL is never used.
	*/
	if (ret == NULL) {
		const char *err = GGDLERROR();
		if (err != NULL) {
			DPRINT_BNDL("unable to open lib: %s\n", err);
		}
		return NULL;
	}
	
	DPRINT_BNDL("new bundle \"%s\" from library\n", location);
	bundle = _ggNewBundle(GG_BUNDLE_DYNAMIC, location, ret);
	if (bundle) goto ok;
	
	GGCLOSELIB(ret);
	
	/* Failed */
	
	return NULL;
	
ok:
	if(bundle) _incUsage(bundle);
	return (gg_bundle)bundle;
}


void ggCloseBundle(gg_bundle _bundle) {
	struct _gg_bundle *bundle = (struct _gg_bundle *)_bundle;
	
	_decUsage(bundle);
	
	if(bundle->usage == 0) {
		switch(bundle->type) {
		case GG_BUNDLE_DYNAMIC:
			GGCLOSELIB(bundle->hand);
			break;
		case GG_BUNDLE_BUILTIN:
			break;
		default:
			break;
		}
		REMOVE_BUNDLE(bundle);
		free(bundle->name);
		free(bundle);
	}
}


void * ggSearchBundle(gg_bundle _bundle, const char *symbol) {
	
	struct _gg_bundle *bundle = (struct _gg_bundle *)_bundle;
	
	switch(bundle->type) {
	case GG_BUNDLE_DYNAMIC:
		return GGGETSYM(bundle->hand, symbol);
	case GG_BUNDLE_BUILTIN:
		return _ggSearchSymtable(bundle->hand, symbol);
	default:
		break;
	}
	return NULL;
}

/*
** Compatibility layer for the former API.
*/

gg_module ggLoadModule(const char *filename, int flags) {
	
	return (gg_module)ggOpenBundle(filename);
	
}

gg_module ggMLoadModule(const void *conf, const char *name,
			const char *version, int flags) {
	const char *filename;
	
	if ((filename = ggMatchConfig(conf, name, version)) == NULL) {
		return GG_MODULE_NULL;
	}
	
	return ggLoadModule(filename, flags);
}

void *ggGetSymbolAddress(gg_module module, const char *symbol)
{
#ifdef GG_SYMPREFIX
	void *ret;
	char *buffer;
	int buffer_len;
	
	buffer_len = strlen(GG_SYMPREFIX) + strlen(symbol) + 1;
	buffer = malloc(buffer_len);
	ggstrlcpy(buffer, GG_SYMPREFIX, buffer_len);
	ggstrlcat(buffer, symbol, buffer_len);
	ret = ggSearchBundle((gg_bundle)module, buffer);
	free(buffer);
	return ret;
#else
	return ggSearchBundle((gg_bundle)module, symbol);
#endif
}

void ggFreeModule(gg_module module) {
	ggCloseBundle((gg_bundle)module);
}
