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

   Mansync needs some macros to be defined by the target:

	MANSYNC_DOFLUSH(vis):
		expands to target-specific flush implementation.

	MANSYNC_ISASYNC(vis):
		evaluates to true or false.  If false, target is flushed.

   Mansync provides:

	void _mansync_start(vis);
	void _mansync_stop(vis);
		start/stop mansync handling (process,thread,etc.)

	void _mansync_ignore(vis);
	void _mansync_cont(vis);
		temporarily start/stop mansync, e.g. during mode set.

	MANSYNC_SETFLAGS(vis,flags)
		mansync management in ggiSetFlags().

	MANSYNC_CHILD_INIT(vis);
	MANSYNC_CHILD_DEINIT(vis);
		you need to call these when visuals are open and closed
		in MANSYNC_CHILD mode...

   Please see display/X, display/aa or display/tile to see how mansync is
   used.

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
   ---------------------------------------------------------------------------

*/

#ifndef MANSYNC_INC
#define MANSYNC_INC

#include <unistd.h>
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
#if !defined(MANSYNC_CHILD) || !defined(MANSYNC_PTHREAD) || !defined(MANSYNC_ALARM)
	#define MANSYNC_CHILD
#endif



#ifdef MANSYNC_CHILD

#include <signal.h>
#include <sys/wait.h>

/* Because each process can only have one signal handler, all mansync visuals
   need to be flushed from one shared handler.  The following structure
   stores information about the mansync visuals.  The first mansync visual
   allocates the structure in the global void *_GGI_mansync_hook. */

typedef struct {
	ggi_visual	**visuals;	/* Dynamically-allocated list of mansync visuals */
	int		nrvisuals;	/* Number of visuals above */
	int		nrsync;		/* SYNC mode usage counter: start or stop mansync when zero. */
	int		childpid;	/* Child process which periodically sends signals to flush */
	void	(*oldsynchandler)(int);	/* Previous signal handler */
} mansync_hook;

extern mansync_hook *_GGI_mansync_hook;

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
	int i;

	signal(MANSYNC_SIGNAL, _mansync_dummy);

	if(_GGI_mansync_hook->nrsync) {
		for(i = 0; i< _GGI_mansync_hook->nrvisuals; i++) {
			if(!MANSYNC_ISASYNC(_GGI_mansync_hook->visuals[i]))
				MANSYNC_DOFLUSH(_GGI_mansync_hook->visuals[i]);
		}
	}

	signal(MANSYNC_SIGNAL,_mansync_handler);
}

static void _mansync_start(ggi_visual *vis)
{
	DPRINT("_mansync_start() (MANSYNC_CHILD) called.\n");

	switch (_GGI_mansync_hook->childpid = fork()) {
		case 0: {
			int ppid = getppid();
			for(;;) {
				usleep(1000000/MANSYNC_FPS);
				if (kill(ppid, MANSYNC_SIGNAL) != 0)
					_exit(0);
			}
			} break;
		case -1:
			fprintf(stderr, "_mansync_start(): fork() failed!\n");
			break;
		default:
			_GGI_mansync_hook->oldsynchandler = signal(MANSYNC_SIGNAL,_mansync_handler);
			MANSYNC_ISASYNC(vis) = 0;
			break;
	}
}

static void _mansync_stop(ggi_visual *vis)
{
	DPRINT("_mansync_stop() (MANSYNC_CHILD) called.\n");

	_mansync_ignore(vis);
	kill(_GGI_mansync_hook->childpid, SIGKILL);
	waitpid(_GGI_mansync_hook->childpid, NULL, 0);
	signal(MANSYNC_SIGNAL, _GGI_mansync_hook->oldsynchandler);
	MANSYNC_ISASYNC(vis) = 1;
}

static void _mansync_ignore(ggi_visual *vis)
{
	signal(MANSYNC_SIGNAL, _mansync_dummy);
}

static void _mansync_cont(ggi_visual *vis)
{
	signal(MANSYNC_SIGNAL, _mansync_handler);
}

#define MANSYNC_SETFLAGS(vis,flags)					\
{									\
	/* Change from async to sync. */				\
	if(MANSYNC_ISASYNC(vis) && !(flags & GGIFLAG_ASYNC) &&		\
		LIBGGI_FB_LINEAR(vis))	/* Don't start mansync if no mode set */	\
	{								\
		if (!_GGI_mansync_hook->nrsync)				\
			_mansync_start(vis);				\
		else							\
			MANSYNC_ISASYNC(vis) = 0;			\
		_GGI_mansync_hook->nrsync++;				\
	}								\
									\
	/* From sync to async */					\
	if(!MANSYNC_ISASYNC(vis) && (flags & GGIFLAG_ASYNC))		\
	{								\
		_GGI_mansync_hook->nrsync--;				\
		if (!_GGI_mansync_hook->nrsync)				\
			_mansync_stop(vis);				\
		else							\
			MANSYNC_ISASYNC(vis) = 1;			\
	}								\
}

/* Allocate _GGI_mansync_hook if not allocated already, and add given
   visual to visual list. */

#define MANSYNC_CHILD_INIT(vis)						\
{									\
	int nrvisuals;							\
									\
	if(!_GGI_mansync_hook) {					\
		_GGI_mansync_hook = _ggi_malloc(sizeof(mansync_hook));	\
		_GGI_mansync_hook->visuals = NULL;			\
	}								\
									\
	nrvisuals = ++_GGI_mansync_hook->nrvisuals;			\
									\
	if ((_GGI_mansync_hook->visuals = realloc(_GGI_mansync_hook->visuals,	\
			sizeof(ggi_visual*)*nrvisuals)) == NULL)	\
		return GGI_DL_ERROR;					\
									\
	_GGI_mansync_hook->visuals[nrvisuals-1] = vis;			\
}


/* Remove given visual from _GGI_mansync_hook.  Free _GGI_mansync_hook 
   if last visual. */

#define MANSYNC_CHILD_DEINIT(vis) 					\
{									\
	int i, nrvisuals = _GGI_mansync_hook->nrvisuals;		\
									\
	for (i = 0; i < nrvisuals; i++) {				\
		if(_GGI_mansync_hook->visuals[i] == vis) {		\
			i++;						\
									\
			if(--_GGI_mansync_hook->nrvisuals) {		\
				memcpy(_GGI_mansync_hook->visuals+i-1,	\
					_GGI_mansync_hook->visuals+i,	\
					sizeof(ggi_visual*) * (nrvisuals-i));	\
									\
				realloc(_GGI_mansync_hook->visuals,	\
					sizeof(ggi_visual*) * (nrvisuals-1));	\
			} else {					\
				free(_GGI_mansync_hook->visuals);	\
				free(_GGI_mansync_hook);		\
				_GGI_mansync_hook = NULL;		\
			}						\
									\
			break;						\
		}							\
	}								\
}



#endif /* MANSYNC_CHILD */





#ifdef MANSYNC_PTHREAD
#include <pthread.h>


static void _mansync_thread(ggi_visual *vis)
{
	while(!MANSYNC_ISASYNC(vis)) {
		usleep(1000000/MANSYNC_FPS);
		MANSYNC_DOFLUSH(vis);
	}
}

static void _mansync_start(ggi_visual *vis)
{
	pthread_t p;

	DPRINT("_mansync_start() (MANSYNC_PTHREAD) called.\n");
	pthread_create(&p, NULL, _mansync_thread, vis);
	MANSYNC_ISASYNC(vis) = 0;
}

static void _mansync_stop(ggi_visual *vis)
{
	DPRINT("_mansync_stop() (MANSYNC_PTHREAD) called.\n");

	/* Thread should die automatically */
	MANSYNC_ISASYNC(vis) = 1;
}

/* Threads can't be arbitrarily suspended so these functions
   terminate/restart the threads instead. */

#define _mansync_ignore(vis)	_mansync_stop(vis)
#define _mansync_cont(vis)	_mansync_start(vis)

#define MANSYNC_SETFLAGS(vis,flags)					\
{									\
	/* Change from async to sync. */				\
	if(MANSYNC_ISASYNC(vis) && !(flags & GGIFLAG_ASYNC))		\
		_mansync_start(vis);					\
									\
	/* From sync to async */					\
	if(!MANSYNC_ISASYNC(vis) && (flags & GGIFLAG_ASYNC))		\
		_mansync_stop(vis);					\
}

#endif	/* MANSYNC_PTHREAD */





#ifdef MANSYNC_ALARM

#if 1
	#error MANSYNC_ALARM currently not working.
#else

#include <signal.h>
#include <sys/time.h>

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
	_GGI_mansync_hook->oldsynchandler = signal(SIGALRM, _mansync_handler);
	alarm(1);
	MANSYNC_ISASYNC = 0;
}

static void _mansync_stop(ggi_visual *vis)
{
	alarm(0);
	signal(SIGALRM, _GGI_mansync_hook->oldsynchandler);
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

#endif
#endif	/* MANSYNC_ALARM */

#endif	/* MANSYNC_INC armor */
