/*
This file is just for testing purpose
*/
#include <stdlib.h>
#include "config.h"
#include <ggi/gg.h>
#include <ggi/internal/gii-dl.h>
#include <ggi/internal/gii_debug.h>
#include <ggi/internal/gii_target.h>


static int _null(gii_input *inp,const char *args,void *argptr)
{
	GIIDPRINT_MISC("input-null-static starting. (args=%s,argptr=%p)\n",
		       args, argptr);
	inp->targetcan=emAll;		/* This should actually be 0. */
	inp->GIIseteventmask(inp,emAll);
	inp->maxfd = 0;
	inp->flags = 0;
	GIIDPRINT_MISC("input-null-static fully up\n");
	
	return 0;
}


static struct gg_symbol _gii_builtins[] = {
	{ "GIIdlinit", _null },
	{ NULL, NULL } 
};

void _giiInitBuiltins(void) {
	ggAddSymtable("gii", _gii_builtins);
}

void _giiExitBuiltins(void) {
	ggDelSymtable("gii");
}
