/* 
   Common code for the implementation of SYNC mode on targets which are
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

   In all cases, target must provide the MANSYNC_DOFLUSH macro which
   expands to the target-specific flush implementation. See display-X or
   display-tile for examples.

   The target must also have a suiting GGIflush() function, see 
   ../X/mode.c for an example.

   ---------------------------------------------------------------------------
   IMPORTANT

   All targets that uses mansync.inc and have the possibility
   that the application can ever open more than one visual
   should adopt the mansync_hook_with_a_clashpreventing_name
   scheme (but with a diffrent name obviously!)
   (If you don't know what this is, have a look at ../X/.*)
 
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
   ---------------------------------------------------------------------------

   Various other macros such as MANSYNC_ISASYNC should be set to e.g. 
       (((Struct Xhooks *)LIBGGI_PRIVATE(vis))->isasync)
   where vis is supplied by the various _mansync* functions.

   Convenience _mansync* functions are provided in case the target needs to
   temporarily disable mansync during mode setting, etc.

*/

#ifndef MANSYNC_INC
#define MANSYNC_INC

#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/wait.h>

#include "ggi-dl.h"

/* Required defines */
#ifndef MANSYNC_DOFLUSH
	#error Target must provide MANSYNC_DOFLUSH macro!
#endif
#ifndef MANSYNC_ISASYNC
	#error Target must provide MANSYNC_ISASYNC!
#endif
#ifndef MANSYNC_SYNCFPS
	#define MANSYNC_FPS	20
#endif





#ifdef MANSYNC_CHILD

#ifndef MANSYNC_CHILDPID
	#error Target must provide MANSYNC_CHILDPID!
#endif
#ifndef MANSYNC_OLDHANDLER
	#error Target must provide MANSYNC_OLDHANDLER!
#endif

#ifndef MANSYNC_SYNCSIGNAL
	#define MANSYNC_SIGNAL	SIGPROF
#endif

static void _mansync_ignore(ggi_visual *vis);

static void _mansync_dummy(int unused)
{
	signal(MANSYNC_SIGNAL, _mansync_dummy);
}

static void _mansync_handler(int unused)
{
	signal(MANSYNC_SIGNAL, _mansync_dummy);
	MANSYNC_DOFLUSH;
	signal(MANSYNC_SIGNAL,_mansync_handler);
}

static void _mansync_start(ggi_visual *vis)
{
        switch (MANSYNC_CHILDPID = fork()) {
	        case 0: {
			int ppid = getppid();
			for(;;) {
				usleep(1000000/MANSYNC_FPS);
				if (kill(ppid, MANSYNC_SIGNAL) != 0)
					_exit(0);
			}
			} break;
	        case -1:
			break;
		default:
			MANSYNC_OLDHANDLER = signal(MANSYNC_SIGNAL,_mansync_handler);
			MANSYNC_ISASYNC = 0;
			break;
	}
}

static void _mansync_stop(ggi_visual *vis)
{
	_mansync_ignore(vis);
	kill(MANSYNC_CHILDPID, SIGKILL);
	waitpid(MANSYNC_CHILDPID, NULL, 0);
	signal(MANSYNC_SIGNAL, MANSYNC_OLDHANDLER);
	MANSYNC_ISASYNC = 1;
}

static void _mansync_ignore(ggi_visual *vis)
{
	signal(MANSYNC_SIGNAL, _mansync_dummy);
}

static void _mansync_cont(ggi_visual *vis)
{
	signal(MANSYNC_SIGNAL, _mansync_handler);
}

#endif /* MANSYNC_CHILD */





#ifdef MANSYNC_PTHREAD
#include <pthread.h>


static void _mansync_thread(ggi_visual *vis)
{
	while(!(LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC)) {
		usleep(1000000/MANSYNC_FPS);
		MANSYNC_DOFLUSH;
	}
}

static void _mansync_start(ggi_visual *vis)
{
	pthread_t p;
	pthread_create(&p, NULL, _mansync_thread, vis);
	MANSYNC_ISASYNC = 0;
}

static void _mansync_stop(ggi_visual *vis)
{
	/* Thread should die automatically */
	MANSYNC_ISASYNC = 1;
}

static void _mansync_ignore(ggi_visual *vis)
{
}

static void _mansync_cont(ggi_visual *vis)
{
}

#endif	/* MANSYNC_PTHREAD */





#ifdef MANSYNC_ALARM

#ifndef MANSYNC_OLDHANDLER
	#error Target must provide MANSYNC_OLDHANDLER!
#endif

#ifdef _AIX
int setitimer (int Which, const struct itimerval *value, struct itimerval *ovalue);
#endif

static void _mansync_dummy(int unused)
{
	struct itimerval tval={{0,00000},{0,200000}};
	signal(SIGALRM, _mansync_dummy);
	setitimer(ITIMER_REAL,&tval,NULL);
}

static void _mansync_handler(int unused)
{ 
	MANSYNC_DOFLUSH;
	struct itimerval tval={{0,00000},{0,200000}};
	signal(SIGALRM, _mansync_handler);
	setitimer(ITIMER_REAL,&tval,NULL);
}

static void _mansync_start(ggi_visual *vis)
{
	MANSYNC_OLDHANDLER = signal(SIGALRM, _mansync_handler);
	alarm(1);
	MANSYNC_ISASYNC = 0;
}

static void _mansync_stop(ggi_visual *vis)
{
	alarm(0);
	signal(SIGALRM, MANSYNC_OLDHANDLER);
	MANSYNC_ISASYNC = 1;
}

static void _mansync_ignore(ggi_visual *vis)
{
	signal(SIGALRM, _mansync_dummy);
}

static void _mansync_cont(ggi_visual *vis)
{
	signal(SIGALRM, _mansync_handler);
}

#endif	/* MANSYNC_ALARM */

#endif	/* MANSYNC_INC armor */
