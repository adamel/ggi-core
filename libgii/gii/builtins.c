#include "config.h"
#include <ggi/gg.h>
#include <stdlib.h>
#include <ggi/internal/gii-dl.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/internal/gii_target.h>


void _giiInitBuiltins(void);
void _giiExitBuiltins(void);


static int _ggbi__(gii_input *inp,const char *args,void *argptr)
{
	GIIDPRINT_MISC("input-fake starting. (args=%s,argptr=%p)\n",
		       args, argptr);
	inp->targetcan=emAll;		/* This should actually be 0. */
	inp->GIIseteventmask(inp,emAll);
	inp->maxfd = 0;
	inp->flags = 0;
	GIIDPRINT_MISC("input-null fully up\n");

	return 0;
}

static struct gg_symbol _filters_builtins[] = {
  { "GIIdlinit_mouse", &_ggbi__ },
  { "GIIdlinit_keytrans", &_ggbi__ },
  { "GIIdlinit_save", &_ggbi__ },
  { "GIIdlinit_tcp", &_ggbi__ },
  { NULL, NULL }
};


static struct gg_symbol _inputs_builtins[] = {
  { "GIIdlinit_null", &_ggbi__ },
  { "GIIdlinit_file", &_ggbi__ },
  { "GIIdlinit_tcp", &_ggbi__ },
  { "GIIdlinit_stdin", &_ggbi__ },
  { "GIIdlinit_x", &_ggbi__ },
  { "GIIdlinit_xwin", &_ggbi__ },
  { "GIIdlinit_mouse", &_ggbi__ },
  { "GIIdlinit_linux_mouse", &_ggbi__ },
  { "GIIdlinit_spaceorb", &_ggbi__ },
  { NULL, NULL }
};

void _giiInitBuiltins(void) {
    ggAddSymtable("filters", _filters_builtins);
    ggAddSymtable("inputs",  _inputs_builtins);
}

void _giiExitBuiltins(void) {
    ggDelSymtable("filters");
    ggDelSymtable("inputs");
}
