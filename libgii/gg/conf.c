/* $Id$
******************************************************************************
  
   LibGG - Configuration handling
  
   Copyright (C) 1997 Jason McMullan	[jmcc@ggi-project.org]
   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]
   Copyright (C) 2005 Eric Faurot	[eric.faurot@gmail.com]
   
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

******************************************************************************
*/

#include "plat.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef HAVE_STRINGS_H
#include <strings.h>
#endif
#include <ctype.h>

#include <ggi/gg.h>
#include <ggi/internal/gg_debug.h>

#define GG_TARGET_MODULE  0
#define GG_TARGET_ALIAS   1

#define FREE(p) if (p != NULL) free(p)

struct _gg_target {
	int               type;
	char              *pattern;
	char              *location;
	char              *symbol;
	struct _gg_target * next;
};

struct _gg_config {
	struct _gg_target * targets;
};

#define BETWEEN(x,a,b) ((x>=a) && (x<=b))
#define is_HTAB(c)   (c == 0x09)
#define is_SP(c)     (c == ' ')
#define is_WSP(c)    (is_HTAB(c) || is_SP(c))
#define is_CHAR(c)   (BETWEEN(c, 0x21, 0xff) && !is_WSP(c))

/* Split a string into at most n words. Put 0 at the relevant places
   and return the number of words */
static int strsplit(char * s, char **r, int n) {
	int seen;
	seen = 0;
	while(1) {
		while(is_WSP(*s)) s++;
		if (*s == 0) break;
		r[seen++] = s;
		while(is_CHAR(*s)) s++;
		if (*s == 0 || seen == n) break;
		*s = 0;
		s++;
	}
	return seen;
}

#define NWORDS 3
#define MAX_INCLUDE_DEPTH 10
static void _doLoad(const char * filename,
		    struct _gg_target **latest,
		    const char*oroot,
		    int depth) {
	char line[2048], root[2048], *w[NWORDS], *c;
	int lineno, n, l;
	struct _gg_target *tgt;
	FILE *file;
	DPRINT("adding config from \"%s\"\n", filename);
	lineno = 0;
	strlcpy(root, oroot, sizeof(root));
	file = fopen(filename, "r");
	while(fgets(line, (sizeof(line)), file) != NULL) {
		lineno += 1;
		n = strsplit(line, w, NWORDS);
		l = 0;
		while(l < n && w[l][0] != '#') l++;
		if (l !=2 ) continue;
		
		if (!strcmp(w[0],".root:")) {
			/* XXX detect truncation */
			if (w[1][0] == '/')
				ggstrlcpy(root, w[1], sizeof(root));
			else
				ggstrlcat(root, w[1], sizeof(root));
			n = strlen(root);
			if (root[n-1] != '/')
				ggstrlcat(root, "/", sizeof(root));
			DPRINT("new root: \"%s\"\n", root);
			continue;
		}
		if (!strcmp(w[0],".include")) {
			if (depth < MAX_INCLUDE_DEPTH)
				_doLoad(w[1], latest, root, depth + 1);
			else
				DPRINT("%s:%i: include recursion too deep.\n",filename, lineno);
			continue;
		}
		
		/* assume it is a target definition */
		if((tgt = calloc(1,sizeof(*tgt))) == NULL)
			goto nomem0;
		tgt->type = GG_TARGET_MODULE;
		if ((tgt->pattern = strdup(w[0])) == NULL)
			goto nomem1;
		tgt->symbol = NULL;
		if ((c = strchr(w[1], ':')) != NULL) {
			*c = 0;
			if ((tgt->symbol = strdup(c+1)) == NULL)
				goto nomem1;
		}
		if(w[1][0] == '/') {
			if((tgt->location = strdup(w[1])) == NULL)
				goto nomem1;
		} else {
			n = strlen(root) + strlen(w[1]) + 1;
			if ((tgt->location = malloc(n)) == NULL)
				goto nomem1;
			ggstrlcpy(tgt->location, root, n);
			ggstrlcat(tgt->location, w[1], n);
		}
		tgt->next = NULL;
		*latest = tgt;
		latest = &(tgt->next);
		DPRINT("new target: \"%s@%s:%s\"\n", tgt->pattern, tgt->location, tgt->symbol);
		continue;
	nomem1:
		FREE(tgt->location);
		FREE(tgt->symbol);
		FREE(tgt->pattern);
		FREE(tgt);
	nomem0:
		DPRINT("out of mem in _doLoad");
		break;
	}
	DPRINT("done with \"%s\"\n", filename);
	fclose(file);
}

gg_config ggLoadConfig(const char * filename) {
	struct _gg_config * res;
	
	DPRINT("ggLoadConfig(\"%s\")\n", filename);
	res = malloc(sizeof(*res));
	if(res == NULL) {
		DPRINT("out of mem in ggLoadConfig.\n");
		return NULL;
	}
	res->targets = NULL;
	_doLoad(filename, &(res->targets), "", 0);
	return (gg_config)res;
}

static int _wildcardMatch(const char * pattern, const char * name) {
	int la, lb, lp, ln;
	char * c;
	for(lp = strlen(pattern), la = 0, c = (char*)pattern; *c; c++, la++)
		if (*c == '*') {
			if (memcmp(name, pattern, la))
				return 0;
			ln = strlen(name);
			lb = lp - la - 1;
			if (memcmp(name + ln - lb, pattern + la + 1, lb))
				return 0;
			return 1;
		}
	return !strcmp(name, pattern);
}

int ggMatchConfig(gg_config cfg, const char * name,
		  char **location, char**symbol,
		  void **state) {
	
	struct _gg_target *target;
	
	if ((*state) == NULL) { /* First try */
		target = ((struct _gg_config *)cfg)->targets;
	} else {
		target = (*(struct _gg_target **)state)->next;
	}
	
	while(target) {
		/* check */
		if(_wildcardMatch(target->pattern, name)) {
			/* if (target->type == GG_TARGET_ALIAS) */
			*location = target->location;
			*symbol   = target->symbol;
			*state = target;
			return 1;
		}
		target = target->next;
	}
	return 0;
}

void ggFreeConfig(gg_config cfg) {
	struct _gg_target *tmp;
	struct _gg_config * _cfg = (struct _gg_config *)cfg;
	
	while(_cfg->targets) {
		tmp = _cfg->targets;
		_cfg->targets = tmp->next;
		FREE(tmp->pattern);
		FREE(tmp->location);
		FREE(tmp->symbol);
		FREE(tmp);
	}
}
