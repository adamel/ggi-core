/* $Id$
******************************************************************************

   LibGG - Init/Exit functions

   Copyright (C) 1998 Marcus Sundberg	[marcus@ggi-project.org]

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
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <ggi/internal/gg.h>

void		*_gg_global_mutex = NULL;
static int	 _ggLibIsUp = 0;

gg_option _gg_optlist[] =
	{
		{ "schedsig", "" },      /* Signal scheduler should use     */
		{ "schedthreads", "" },  /* Number of threads in scheduler  */
		{ "schedhz", "" },       /* scheduler granularity           */
		{ "banswar", "" }        /* report certain SWARs as missing */
	};

/* Option indices are in ggi/internal/gg.h */

#define NUM_OPTS        (sizeof(_gg_optlist)/sizeof(gg_option))

int ggInit(void)
{
	int ret;
	if (_ggLibIsUp > 0) {
		/* Initialize only at first call. */
		_ggLibIsUp++;
		return 0;
	}

	/* Implement GG_OPTS environment variable */
	if (getenv("GG_OPTS") != NULL) {
		/* Apply defaults.  Do this every time in case LibGG exited
		 * and setenv() used, then LibGG reinitialized.
		 */
		strcpy(_gg_optlist[_GG_OPT_SCHEDSIG].result, "no");
		strcpy(_gg_optlist[_GG_OPT_SCHEDTHREADS].result, "1");
		strcpy(_gg_optlist[_GG_OPT_SCHEDHZ].result, "60");
		strcpy(_gg_optlist[_GG_OPT_BANSWAR].result, "no");
		if (ggParseOptions(getenv("GG_OPTS"), 
				   _gg_optlist, NUM_OPTS) == NULL) {
			fprintf(stderr, "LibGG: error in $GG_OPTS\n");
			return GGI_EARGINVAL;
		}
        }
	/* parse -banswar flag (easier done here due to code layout) */
	if (_gg_optlist[_GG_OPT_BANSWAR].result != "n") {
		errno = 0;
#ifdef GG_HAVE_INT64
		swars_enabled = ~strtoull(_gg_optlist[_GG_OPT_BANSWAR].result,
					  NULL, 16);
#else
		swars_enabled = ~strtoul(_gg_optlist[_GG_OPT_BANSWAR].result,
					 NULL, 16);
#endif
		if (errno) fprintf(stderr, "LibGG: bad -banswar\n");
	}


	ret = _ggInitLocks();
	if (ret != 0) {
		fprintf(stderr, "LibGG: mutex init failed\n");
		return ret;
	}

	if ((_gg_global_mutex = ggLockCreate()) == NULL) {
		_ggExitLocks();
		return GGI_EUNKNOWN;
	}

	_ggLibIsUp++;
	return 0;
}

int ggExit(void)
{
	if (!_ggLibIsUp) return GGI_ENOTALLOC;

	_ggLibIsUp--;
	if (_ggLibIsUp > 0) {
		return _ggLibIsUp;
	}

        _gg_cleanup_graceful() 
#if HAVE_EXIT
          && exit(0);
#else
        ;
#endif

	ggLockDestroy(_gg_global_mutex);
	_ggExitLocks();

	return 0;
}


