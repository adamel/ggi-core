/* $Id$
***************************************************************************

   LibGG - General Module loading code

   Copyright (C) 2004  Eric Faurot [eric.faurot@info.unicaen.fr]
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

#include <ggi/gg.h>


#define GG_BUNDLE_DYNAMIC 0
#define GG_BUNDLE_BUILTIN 1

#define GG_DIRECTIVE_BUILTIN "/!builtin:"

struct _gg_bundle {
	char  *  name;
	int      type;
	int      usage;
	void  *  hand;
	struct _gg_bundle * prev;
	struct _gg_bundle * next;
};

struct _gg_symtable {
	const  char * name;
	struct gg_symbol    * symbols;
	struct _gg_symtable * next;
};

static struct _gg_symtable * _symtables = NULL;
static struct _gg_bundle   * _bundles   = NULL;


/*
** Symbol tables
*/

int _ggNewSymtable(const char * name, struct gg_symbol * symbols) {
	struct _gg_symtable * n;
	
	n = _symtables;
	while(n) {
		if (!strcmp(n->name, name))
			break;
		n = n->next;
	}
	
	if(n) {
		ggDPrintf(1,"LibGG","symtable '%s' already registered\n",name);
		return GGI_EBUSY;
	}
	
	n = malloc(sizeof(*n));
	if (n == NULL) {
		ggDPrintf(1, "LibGG", "out of memory in _ggSymtable()\n");
		return GGI_ENOMEM;
	}
	
	n->name    = name;
	n->symbols = symbols;
	n->next    = _symtables;
	
	_symtables = n;
	
	return GGI_OK;
}

void _ggDelSymtable(const char * name) {
	struct _gg_symtable ** n;
	
	n = &_symtables;
	while(*n) {
		if (!strcmp((*n)->name, name))
			break;
		n = &((*n)->next);
	}
	
	if (*n == NULL) {
		ggDPrintf(1, "LibGG", "symtable '%s' not registered\n",name);
		return ;
	}
	
	if ((*n)->used) {
		ggDPrintf(1, "LibGG", "symtable '%s' in use (%i)\n",name,
			  (*n)->used);
		return ;
	}
	
	*n = (*n)->next;
	free(*n);
}


static
void * _ggSearchSymtable(struct _gg_symtable * symtable, const char * symbol) {
	struct gg_symbol * res;
	
	res = symtable->symbols;
	while(res->name) {
		if(!strcmp(res->name, symbol))
			return res->addr;
		res++;
	}
	
	return NULL;
}



static struct _gg_symtable * _trySymtables(const char * name) {
	struct _gg_symtable * res;
	int i;
	
	for(i=0; i < sizeof(GG_DIRECTIVE_BUILTIN)-1; i++)
		if (name[i] != GG_DIRECTIVE_BUILTIN[i])
			return NULL;
	
	name = name+i;	
	res = _symtables;
	while(res) {
		if (!strcmp(res->name, name))
			return res;
		res = res->next;
	}
	return NULL;
}

/*
** Bundles
*/

static struct _gg_bundle * _ggNewBundle(int type, const char * location, void * hand) {
	struct _gg_bundle   * res;
	res = malloc(sizeof(*res));
	if (res == NULL) {
		ggDPrintf(1, "LibGG", "out of memory in _ggNewBundle()\n");
		return NULL;
	}
	res->name  = strdup(location);
	if (res->name == NULL) {
		ggDPrintf(1, "LibGG", "out of memory in _ggNewBundle()\n");
		free(res);
		return NULL;
	}
	res->type  = type;
	res->usage = 1;
	res->hand  = hand;
	res->prev  = NULL;
	res->next  = _bundle;
	if (_bundle) _bundle->prev = res;
	_bundle    = res;
	return res;
}

gg_bundle ggGetBundle(const char *location, int flags) {
	
	struct _gg_bundle   * res;
	struct _gg_symtable * symtable;
	void   * ret;
	
	ggDPrintf(1, "LibGG", "ggGetBundle(\"%s\", %x)\n", location, flags);
	
	/* See if it is already there */
	
	res = _bundles;
	while(res) {
		if (strcmp(res->location, location) == 0) {
			res->usage++;
			return (gg_bundle)res;
		}
		res = res->next;
	}
	
	/* Try builtins */
	
	symtable = _trySymtables(location);
	if(symtable) {
		return (gg_bundle)_ggNewBundle(GG_BUNDLE_BUILTIN, location, symtable);
	}
	
	/* Fallback to system dl */
	
	if ((flags & GG_MODULE_GLOBAL) != 0) {
		ret = GGOPENLIBGLOBAL(location);
	} else {
		ret = GGOPENLIB(location);
	}
	if (ret == NULL) {
		const char *err = GGDLERROR();
		if (err != NULL) {
			ggDPrintf(1, "LibGG", "unable to open lib: %s\n", err);
		}
		return NULL;
	}
	
	res = _ggNewBundle(GG_BUNDLE_BUILTIN, location, ret);
	if(res == NULL) GGDLCLOSELIB(ret);
	
	return (gg_bundle)res;
}



void ggDropBundle(gg_bundle _bundle) {
	
	struct _gg_bundle *bundle = (struct _gg_bundle *)_bundle;
	
	bundle->usage--;
	
	if(bundle->usage == 0) {
		switch(bundle->type) {
		case GG_BUNDLE_DYNAMIC:
			GGCLOSELIB(bundle->handle);
			break;
		case GG_BUNDLE_BUILTIN:
			break;
		default:
			break;
		}
		if(bundle->prev) {
			bundle->prev->next = bundle->next;
		} else {
			_bundles = bunde->next;
		}
		if(bundle->next) {
			bundle->next->prev = bundle->prev;
		}
		free(bundle->name);
		free(bundle);
	}
}




void * ggBundleLookup(gg_bundle bundle, const char *symbol) {
	
	struct _gg_bundle *bundle = (struct _gg_bundle *)_bundle;
	
	switch(bundle->type) {
	case GG_BUNDLE_DYNAMIC:
		return GGGETSYM(bundle->handle, symbol);
	case GG_BUNDLE_BUILTIN:
		return _ggSearchSymtable(bundle->handle, symbol);
	default:
		break;
	}
	return NULL;
}



/*
** Legacy API
*/

 
gg_module ggLoadModule(const char *filename, int flags)
{
	return (gg_module)ggGetBundle(filename, flags);
}

gg_module ggMLoadModule(const void *conf, const char *name,
			const char *version, int flags)
{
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
	ret = ggBundleLookup((gg_bundle)module, buffer);
	free(buffer);
	return ret;
#else
	return ggBundleLookup((gg_bundle)module, symbol);
#endif
}

void ggFreeModule(gg_module module)
{
	ggDropBundle((gg_bundle)module);
}
