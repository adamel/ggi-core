/* 
   Helper library for the implementation of SYNC mode on targets which are
   inherently ASYNC (e.g. X) and require manual flushes of the framebuffer.

   Copyright (C) 1998 Steve Cheng      [steve@ggi-project.org]
   Copyright (C) 1998 Marcus Sundberg  [marcus@ggi-project.org]

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
*/

/* 
   There are currently three methods of doing the above:

   MANSYNC_CHILD: A child process, periodically signalling the parent to flush
   MANSYNC_PTHREAD: A new thread which periodically flushes the framebuffer
   MANSYNC_ALARM: (for completeness) An alarm is set up to signal flushes

   A target wishing to use mansync should open mansync with _ggiAddDL()
   in it's own GGIdlinit().
   It must pass a pointer to a _ggi_opmansync structure as the argument
   to _ggiAddDL(), and must define the following macros:

   MANSYNC_init(vis)
   MANSYNC_deinit(vis)
   MANSYNC_start(vis)
   MANSYNC_stop(vis)
   MANSYNC_ignore(vis)
   MANSYNC_cont(vis)

   which is supposed to call the functions in _ggi_opmansync respectively.

   Mansync provides the following functions:

	int _GGI_mansync_init(vis);
	int _GGI_mansync_deinit(vis);
		Initialize/deinitialize mansync for given visual.

	int _GGI_mansync_start(vis);
	int _GGI_mansync_stop(vis);
		Start/stop mansync handling. (process,thread,etc.)
		You don't need to explicitly call these; 
		MANSYNC_SETFLAGS does it for you.

	int _GGI_mansync_ignore(vis);
	int _GGI_mansync_cont(vis);
		Temporarily start/stop mansync, e.g. during mode set.
		It is o.k. to use them even if mansync has not been started.

	MANSYNC_SETFLAGS(vis,flags)
		mansync management in ggiSetFlags().

   (The above functions return 0 if successful, -1 if not.)

   Please see display/X, display/aa or display/tile to see how mansync is
   used.  The functions should be transparent enough.

   ---------------------------------------------------------------------------
   IMPORTANT

   All targets that uses mansync.inc and can only have one
   visual per application open at a time should have a
   global variable:

   static int __GGI_<TARGETNAME>_inuse=0;

   And at the top of GGIdlinit:

   if (__GGI_<TARGETNAME>_inuse)
	return GGI_DL_ERROR;
   __GGI_<TARGETNAME>_inuse++;

   And at the end of GGIdlcleanup:

   __GGI_<TARGETNAME>_inuse--;

   Also please see locking mansync visuals, at the end of this file.  You're 
   responsible for locking your own visual, not mansync!
   ---------------------------------------------------------------------------

*/


#ifndef MANSYNC_H
#define MANSYNC_H

#include <ggi/internal/ggi-dl.h>

#define MANSYNC_FPS	20	/* Number of frames per second */


/* We rely on the first member of mansync_hook to be int isasync.
   mansync_hook is defined in individual *.c file. */

#define MANSYNC_ISASYNC(vis)	(*(int *)(vis->helperpriv))


/* Exported functions */

typedef struct {
	int (*init)(ggi_visual *vis);
	int (*deinit)(ggi_visual *vis);

	int (*start)(ggi_visual *vis);
	int (*stop)(ggi_visual *vis);

	int (*ignore)(ggi_visual *vis);
	int (*cont)(ggi_visual *vis);
} _ggi_opmansync;
	
int _GGI_mansync_init(ggi_visual *vis);
int _GGI_mansync_deinit(ggi_visual *vis);

int _GGI_mansync_start(ggi_visual *vis);
int _GGI_mansync_stop(ggi_visual *vis);

int _GGI_mansync_ignore(ggi_visual *vis);
int _GGI_mansync_cont(ggi_visual *vis);


/* Convenience macro */

#define MANSYNC_SETFLAGS(vis,flags)					\
{									\
	/* Change from async to sync. */				\
	if(MANSYNC_ISASYNC(vis) && !(flags & GGIFLAG_ASYNC) &&		\
		LIBGGI_APPLIST(vis)->num)  /* Don't start mansync if no DB */	\
		MANSYNC_start(vis);				\
									\
	/* From sync to async */					\
	else if(!MANSYNC_ISASYNC(vis) && (flags & GGIFLAG_ASYNC))	\
		MANSYNC_stop(vis);					\
}


/* Locking mansync visuals:

   Huge Hack!!!
   If multi-threading support is disabled, mansync visuals must still
   lock themselves because mansync activates asynchronously.

   If multi-threading support is enabled, all is well, these are simply
   synonyms for the standard visual-locking macros.

   DO NOT use MANSYNC_LOCK(vis) in your ggiFlush() because this can cause a
   deadlock with non-pthread mansync.  Use MANSYNC_TRYLOCK(vis) instead (and
   return if locked already).
*/

#ifndef USE_THREADS

/* I know, this is not guaranteed to be atomic.
   If you care about this then enable multi-threading support (or don't use
   mansync at all :-) */
#define MANSYNC_MUTEX(vis)    ((int *)(vis->helperpriv)[1])

#define MANSYNC_LOCK(vis) \
	while(MANSYNC_LOCK(vis)++!=0) \
		{MANSYNC_LOCK(vis)--;usleep(1000);}

#define MANSYNC_UNLOCK(vis)	(MANSYNC_LOCK(vis)--)
#define MANSYNC_TRYLOCK(vis)	(MANSYNC_LOCK(vis)++ ? MANSYNC_LOCK(vis)-- : 0)

#else /* defined(USE_THREADS) */

#define MANSYNC_LOCK(vis)	_ggiLock(vis)
#define MANSYNC_UNLOCK(vis)	_ggiUnlock(vis)
#define MANSYNC_TRYLOCK(vis)	_ggiTryLock(vis)

#endif


#endif /* MANSYNC_H armor */
