#include <ggi/internal/ggi-dl.h>
#include "mansync.h"

int GGIdlinit(ggi_visual *visual,const char *args)
{
	_ggi_opmansync *ops = (_ggi_opmansync *) args;
	
	if (ops == NULL)
		ggiPanic("Target tried to use mansync helper in a wrong way!\n");

	ops->init   = _GGI_mansync_init;
	ops->deinit = _GGI_mansync_deinit;
	ops->start  = _GGI_mansync_start;
	ops->stop   = _GGI_mansync_stop;
	ops->ignore = _GGI_mansync_ignore;
	ops->cont   = _GGI_mansync_cont;

	return 0;
}

int GGIdlcleanup(ggi_visual *visual)
{
	return 0;
}

#include <ggi/internal/ggidlinit.h>
