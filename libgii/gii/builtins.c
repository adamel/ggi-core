#include "config.h"
#include <ggi/gg.h>
#include <stdlib.h>
#include <ggi/internal/gii-dl.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/internal/gii_target.h>


void _giiInitBuiltins(void);
void _giiExitBuiltins(void);

#ifdef BUILTIN_FILTER_MOUSE
extern void * filter_mouse;
#endif
#ifdef BUILTIN_FILTER_KEYTRANS
extern void * filter_keytrans;
#endif
#ifdef BUILTIN_FILTER_SAVE
extern void * filter_save;
#endif
#ifdef BUILTIN_FILTER_TCP
extern void * filter_tcp;
#endif

static struct gg_symbol filters[] = {
#ifdef BUILTIN_FILTER_MOUSE
	{ "mouse", &filter_mouse },
#endif
#ifdef BUILTIN_FILTER_KEYTRANS
	{ "keytrans", &filter_keytrans },
#endif
#ifdef BUILTIN_FILTER_SAVE
	{ "save", &filter_save },
#endif
#ifdef BUILTIN_FILTER_TCP
	{ "tcp", &filter_tcp },
#endif
	{ NULL, NULL }
};


#ifdef BUILTIN_INPUT_NULL
extern void * input_null;
#endif

static struct gg_symbol inputs[] = {
#ifdef BUILTIN_INPUT_NULL
	{ "null", &input_null },
#endif
	{ NULL, NULL }
};

void _giiInitBuiltins(void)
{
	ggAddSymtable("/filters", filters);
	ggAddSymtable("/inputs",  inputs);
}

void _giiExitBuiltins(void)
{
	ggDelSymtable("/filters");
	ggDelSymtable("/inputs");
}
