/* $Id$
******************************************************************************

   Task scheduler implementation using various alarm/timer/signal mechanisms.

   Copyright (C) 1998  Steve Cheng     [steve@ggi-project.org]
   Copyright (C) 2004  Brian S. Julin  [skids@users.sourceforge.net]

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

#include <ggi/internal/gg.h>

static int _gg_task_alarm_start(void) {
  fprintf(stderr, "alarm_start\n");
  return 0;
}

static int _gg_task_itimer_start(void) {
fprintf(stderr, "itimer_start\n");
  return 0;
}

int _gg_task_alarm_init(_gg_task_fn *start, _gg_task_fn *stop, 
			_gg_task_fn *xit, int rate) {
  *start = *stop = *xit = _gg_task_alarm_start;
  return 0;
}

int _gg_task_itimer_init(_gg_task_fn *start, _gg_task_fn *stop, 
			 _gg_task_fn *xit, int rate) {
  *start = *stop = *xit = _gg_task_itimer_start;
  return 0;
}

#if 0

#include <string.h>
#include <stdlib.h>
#include <signal.h>

#define DO_ALARM
#define DO_ITIMER
#define DO_CHILD

#ifdef ITIMER_FOO
#include <sys/time.h>
#else
#undef DO_ITIMER
#endif

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#else
#undef DO_CHILD
#undef DO_ALARM
#endif

#ifdef HAVE_SYS_WAIT_H
#include <sys/wait.h>
#else
#undef DO_CHILD
#endif

#ifdef _AIX
int setitimer (int Which, const struct itimerval *value, struct itimerval *ovalue);
#endif

#include <ggi/internal/gg.h>

#define _GG_SIG_ABSURD_RATE 1000

/* TODO: move _GG_TASK_DEFSIG to system.h or plat.h and autoconf it */
#define _GG_TASK_DEFSIG SIGPROF

struct {
	int sig;		 /* Number of signal used, if any */
	void (*oldhandler)(int); /* previous handler, if any      */
	int rate;		 /* rate in usecs                 */
        int pid;		 /* pid of child process, if any  */
	struct tv lasttime;	 /* The last time the handler was invoked */
	int skip;	 	 /* How many times to skip running scheduler */
	int done;	 	 /* Set when the scheduler should terminate */
} _gg_task_sig;


/* This is the handler invoked when a signal arrives.  At this point
 * it does not matter if we are using alarm, itimer, or a child process.
 */
static void _gg_task_handler(int unused)
{
	struct timeval nexttv;
#ifndef HAVE_SIGPENDING
	struct timeval newtv;
#endif

	/* The behavior of signals arriving while we are in this handler
	 * is different on different systems.  By explicitly ignoring the
	 * signal here, even on systems where it is not necessary to do 
	 * so, we make the behavior the same on all systems.
	 *
	 * We know the signal will not arrive before we do this, because 
	 * we have not requested it yet.
	 */
	signal(_gg_sched_sig.sig, SIG_IGN);

	/* Check if the scheduler was stopped.   Cleanup is handled
	 * elsewhere, we just need to ignore stray signals that
	 * could not be cancelled, and return control to the previous
	 * signal handler.
	 */
	if (_gg_sched_sig.done) {
		signal(_gg_sched_sig.sig, _gg_sched_sig.oldhandler);
		return;
	}

	/* The .restart hook will request the next signal.  We do this now
	 * to limit drift caused by executing code between requests.  
	 * If it is possible, .restart will try to adjust for any drift
	 * that has occured in spite of this.
	 *
	 * On return nexttv will contain the time at which we expect 
	 * the next tick to arrive.  The .skip member may also be set
	 * if it is detected that something awry has occured.
	 */
	_gg_task_sig_restart(&nexttv);

	/* In the event that the tasks take too long to run, or the 
	 * program is suspended, we skip a few ticks so as not to 
	 * deny the main program processor time.
	 */
	if (_gg_task_sig.skip) {
		_gg_task_sched.skip--;
		goto skip;
	}

	/* Now we run the tasks pending in the scheduler. */
	if (_gg_sched_tick()) {
		/* There were no tasks, so we shut down the scheduler. */
		_gg_sched_sig.done = 1;

#ifdef DO_CHILD
		/* The child-process-based scheduler needs to do some 
		 * cleanup here (kills the child)
		 */
		if (_gg_sched_sig.pid) _gg_sched_child_stop();
#endif
	}

	/* Now we check to see if we think we can 
#ifdef HAVE_SIGPENDING

	ggCurTime(&oldtv);

	/* There's technically no problem with setting tv_usec > 1000000 
	 * unless it is passed to a function, but JIC, CYA.  We might
	 * run up against a really strict compiler someday, might as
	 * well do the math correctly now.
	 */
	expecttv = _GG_sched.lasttick;
	expectick.tv_sec += _GG_sched.ticklate.tv_sec;
	if (1000000 - expecttv.tv_usec > _GG_sched.ticklate.tv_usec) {
		expecttv.tv_sec++;
		expecttv.tv_usec = 1000000 - expecttv.tv_usec;
		expecttv.tv_usec = 
		  _GG_sched.ticklate.tv_usec - expecttv.tv_usec;
	} else expectick.tv_usec += _GG_sched.ticklate.tv_usec;

	/* This tick is late, tell anyone who wants to know. */
	if (expecttv.tv_sec < oldtv.tv_sec || 
	    expecttv.tv_usec < oldtv.tv_usec) { 
		_GG_sched_late();
		_GG_resync(&expecttv);
	}






	expecttv = oldtv;
	expectick.tv_sec += _GG_sched.ticksize.tv_sec;
	if (1000000 - expecttv.tv_usec > _GG_sched.ticksize.tv_usec) {
		expecttv.tv_sec++;
		expecttv.tv_usec = 1000000 - expecttv.tv_usec;
		expecttv.tv_usec = 
		  _GG_sched.ticksize.tv_usec - expecttv.tv_usec;
	} else expectick.tv_usec += _GG_sched.ticksize.tv_usec;



	/* Inform anyone who wants to know if we think we missed a tick */

#ifdef HAVE_SIGPENDING

	do {
		sigset_t set;

		sigpending(&set);
		if (sigismember(&set, _GG_sched.sig)) 
			_GG_sched_overrun();
	} while(0);

#else /* HAVE_SIGPENDING */

	ggCurTime(&newtv);
	if (expecttv.tv_sec > oldtv.tv_sec || 
	    expecttv.tv_usec > oldtv.tv_usec)
		_GG_sched_overrun();

#endif /* HAVE_SIGPENDING */

	/* We 
	expecttv = _GG_sched.lasttick;
	expectick.tv_sec += _GG_sched.ticksize.tv_sec;
	if (1000000 - expecttv.tv_usec > _GG_sched.ticksize.tv_usec) {
		expecttv.tv_sec++;
		expecttv.tv_usec = 1000000 - expecttv.tv_usec;
		expecttv.tv_usec = 
		  _GG_sched.ticksize.tv_usec - expecttv.tv_usec;
	} else expectick.tv_usec += _GG_sched.ticksize.tv_usec;
	_GG_sched.lasttick = expecttv;

 skip:
	signal(_GG_sched.sig, _GG_sched_handler);
}



/* Common initialization */
static int _gg_task_sig_init(int rate) {

	/* Minimum scheduler rate is 1HZ.  Because I'm lazy. */
	if (rate < 1) return GGI_EARGINVAL;
	if (rate > _GG_SIG_ABSURD_RATE) return GGI_EARGINVAL;
	_gg_task_sig.rate = 1000000/rate;

	/* Parse signal to use from GG_OPTS */
	_gg_task_sig.sig = _GG_TASK_DEFSIG;
	if (_gg_optlist[_GG_OPT_SCHEDSIG].result[0] != 'n') {
		unsigned long sig;
                sig = strtoul(_gg_optlist[_GG_OPT_SCHEDSIG].result, NULL, 10);
                if (!sig) return GGI_EARGINVAL;
                _gg_task_thread.sig = sig;
        }

	return 0;
}


static int _gg_task_child_start(void) {

	GGDPRINT("Scheduler starting child.\n");

	_GG_sched.pid = fork();

	/* TODO: exec() a tinier binary after fork to save memory.
	 * (e.g. if the app has a lot of r/w data that will CoW new blocks)
	 */

	while (!GG_sched.pid) { 
		ggUSleep(_GG_sched.rate);
		if (kill(ppid, _GG_sched.sig) != 0) {
			GGDPRINT("Child failed to kill.\n");
			exit(0);
		}
	} /* while loop never falls through once entered. */
	if (GG_sched.pid < 0) {
		fprintf(stderr, "scheduler fork() failed!\n");
		return GGI_EFAILED;
	}

	/* We are the parent */
	_GG_sched.oldhandler = signal(_GG_sched.sig, _GG_task_handler);

	return 0;
}

static int _gg_task_child_stop(void) {

	GGDPRINT("Scheduler stopping child.\n");

	signal(_GG_sched.sig, SIG_IGN);
	kill(_GG_sched.pid, SIGKILL);
	waitpid(_GG_sched.pid, NULL, 0);
	signal(_GG_sched.sig, _GG_sched.oldhandler);

	return 0; 
}

/* No cleanup beyond _stop needed. */
static int _gg_task_sig_exit(void) {
	return 0;
}




/* Chopped up code from mansync to be used in implementation */

static void _GGI_mansync_dummy(int unused)
{
	struct itimerval tval={{0,00000},{0,200000}};
	signal(SIGALRM, _GGI_mansync_dummy);
	setitimer(ITIMER_REAL,&tval,NULL);
}


static void _GGI_mansync_handler(int unused)
{ 
	int i;
	struct itimerval tval={{0,00000},{0,200000}};

	signal(SIGALRM, _GGI_mansync_dummy);

	if(_GGI_mansync_state.nrsync) {
		for(i = 0; i< _GGI_mansync_state.nrvisuals; i++) {
			if(!MANSYNC_ISASYNC(_GGI_mansync_state.visuals[i]))
				ggiFlush(_GGI_mansync_state.visuals[i]);
		}
	}

	signal(SIGALRM, _GGI_mansync_handler);
	setitimer(ITIMER_REAL,&tval,NULL);
}


int _GGI_mansync_start(ggi_visual *vis)
{
	GGIDPRINT("_GGI_mansync_start() (MANSYNC_ALARM) called.\n");

	if(!MANSYNC_ISASYNC(vis))
		return -1;

	MANSYNC_ISASYNC(vis) = 0;

	if (_GGI_mansync_state.nrsync) {
		_GGI_mansync_state.nrsync++;
		return 0;
	}

	_GGI_mansync_state.oldsynchandler = signal(SIGALRM, _GGI_mansync_handler);
	alarm(1);

	return 0;
}


int _GGI_mansync_stop(ggi_visual *vis)
{
	GGIDPRINT("_GGI_mansync_stop() (MANSYNC_ALARM) called.\n");

	if(MANSYNC_ISASYNC(vis))
		return -1;

	MANSYNC_ISASYNC(vis) = 1;

	if (--_GGI_mansync_state.nrsync)
		return 0;	/* Continue alarm if other visuals left */

	alarm(0);
	signal(SIGALRM, _GGI_mansync_state.oldsynchandler);

	return 0; 
}


int _GGI_mansync_ignore(ggi_visual *vis)
{
	if (MANSYNC_ISASYNC(vis)) 
		return -1;
	
	signal(SIGALRM, _GGI_mansync_dummy);

	return 0;
}


int _GGI_mansync_cont(ggi_visual *vis)
{
	if (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC) {
		/* Obscure situation where a visual called _mansync_ignore(),
		   then sets its flags to ASYNC before calling this.
		   Other visuals' mansync would have been stuck. */
		if (_GGI_mansync_state.nrsync) {
			signal(SIGALRM, _GGI_mansync_handler);
			return 0;
		}
		else
			return -1;
	}

	if (MANSYNC_ISASYNC(vis))
		return _GGI_mansync_start(vis);
	else
		signal(SIGALRM, _GGI_mansync_handler);

	return 0;
}



/* After a task is removed from the queue, see if we have to stop 
 * the child (i.e. there are no tasks left.)  In any case, this 
 * performs the decrement of the nrtask field.  It assumes
 * any locking concerns have already been addressed.
 */
int _GG_kicker_stop(void)
{

}



static void _GGI_mansync_dummy(int unused)
{

}


int _GGI_mansync_start(ggi_visual *vis)
{
	GGIDPRINT("_GGI_mansync_start() (MANSYNC_ALARM) called.\n");

	if(!MANSYNC_ISASYNC(vis))
		return -1;

	MANSYNC_ISASYNC(vis) = 0;

	if (_GGI_mansync_state.nrsync) {
		_GGI_mansync_state.nrsync++;
		return 0;
	}

	_GGI_mansync_state.oldsynchandler = signal(SIGALRM, _GGI_mansync_handler);
	alarm(1);

	return 0;
}


int _GGI_mansync_stop(ggi_visual *vis)
{
	GGIDPRINT("_GGI_mansync_stop() (MANSYNC_ALARM) called.\n");

	if(MANSYNC_ISASYNC(vis))
		return -1;

	MANSYNC_ISASYNC(vis) = 1;

	if (--_GGI_mansync_state.nrsync)
		return 0;	/* Continue alarm if other visuals left */

	alarm(0);
	signal(SIGALRM, _GGI_mansync_state.oldsynchandler);

	return 0; 
}


int _GGI_mansync_ignore(ggi_visual *vis)
{
	if (MANSYNC_ISASYNC(vis)) 
		return -1;
	
	signal(SIGALRM, _GGI_mansync_dummy);

	return 0;
}


int _GGI_mansync_cont(ggi_visual *vis)
{
	if (LIBGGI_FLAGS(vis) & GGIFLAG_ASYNC) {
		/* Obscure situation where a visual called _mansync_ignore(),
		   then sets its flags to ASYNC before calling this.
		   Other visuals' mansync would have been stuck. */
		if (_GGI_mansync_state.nrsync) {
			signal(SIGALRM, _GGI_mansync_handler);
			return 0;
		}
		else
			return -1;
	}

	if (MANSYNC_ISASYNC(vis))
		return _GGI_mansync_start(vis);
	else
		signal(SIGALRM, _GGI_mansync_handler);

	return 0;
}


/*  Add given visual to _GGI_mansync_state list. */

int _GGI_mansync_init(ggi_visual *vis)
{
	int nrvisuals;

	vis->helperpriv = _ggi_malloc(sizeof(struct mansync_hook));
	MANSYNC_ISASYNC(vis) = 1;	/* Yes, this SHOULD be initialized to 1. */

	nrvisuals = ++_GGI_mansync_state.nrvisuals;

	GGIDPRINT("_GGI_mansync_init(): nrvisuals = %d\n", nrvisuals);

	_GGI_mansync_state.visuals = _ggi_realloc(
		_GGI_mansync_state.visuals, sizeof(ggi_visual*)*nrvisuals);

	_GGI_mansync_state.visuals[nrvisuals-1] = vis;
	
	return 0;
}


/* Remove given visual from _GGI_mansync_state.  */

int _GGI_mansync_deinit(ggi_visual *vis)
{
	int i, nrvisuals = _GGI_mansync_state.nrvisuals;

	_GGI_mansync_stop(vis);

	for (i = 0; i < nrvisuals; i++) {
		if(_GGI_mansync_state.visuals[i] == vis) {
			i++;

			if(--_GGI_mansync_state.nrvisuals) {
				memmove(_GGI_mansync_state.visuals+i-1,
					_GGI_mansync_state.visuals+i,
					sizeof(ggi_visual*) * (nrvisuals-i));

				_GGI_mansync_state.visuals = _ggi_realloc(
					_GGI_mansync_state.visuals,
					sizeof(ggi_visual*) * (nrvisuals-1));
			} else {
				free(_GGI_mansync_state.visuals);
				_GGI_mansync_state.visuals = NULL;
			}

			break;
		}
	}
	
	free(vis->helperpriv);
	vis->helperpriv = NULL;

	return 0;
}



int _GG_init_sched_child(gg_sched *sched, int sigval) {
	if (!sigval) sigval = SIGPROF;
	/* TODO: OS-dependent rejection of invalid signals */
	memset(&_GG_sched, 0, sizeof(_GG_sched));
	_GG_sched.sig = sigval;
	_GG_sched.method = SCHED_METHOD_CHILD;
	sched->startfn = _GG_sched_start_child;
	sched->stopfn = _GG_sched_stop_child;
	sched->ratefn = _GG_sched_rate_child;
	return 0;
}

int _GG_init_sched_itimer(gg_sched *sched) {
	memset(&_GG_sched, 0, sizeof(_GG_sched));
	_GG_sched.sig = SIGALRM;
	_GG_sched.method = SCHED_METHOD_ITIMER;
	sched->startfn = _GG_sched_start_itimer;
	sched->stopfn = _GG_sched_stop_itimer;
	sched->ratefn = _GG_sched_rate_itimer;
}

#endif
