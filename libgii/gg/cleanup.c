/* $Id$
******************************************************************************

   LibGG - Functions for adding and removing cleanup callbacks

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
#include <ggi/internal/gg.h>

#ifdef HAVE_UNISTD_H
#include <unistd.h>
#endif
#ifdef HAVE_SIGNAL_H
#include <signal.h>
#endif

typedef struct funclist {
	ggcleanup_func	*func;
	void		*arg;
	struct funclist	*next;
} funclist;

static funclist *firstfunc = NULL;
static ggcleanup_func *currentfunc = NULL;
static int is_registered = 0;
static int force_exit = 0;


static void do_cleanup(void)
{
	funclist *curr = firstfunc, *prev;
	
	while (curr != NULL) {
		currentfunc = curr->func;
		curr->func(curr->arg);
		prev = curr;
		curr = curr->next;
		currentfunc = NULL;
		/* Make sure we don't call the function again */
		ggUnregisterCleanup(prev->func, prev->arg);
	}
}

/* Wrapper to call from ggExit for graceful library de-initialization */
int _gg_cleanup_graceful(void) {
	do_cleanup();
	return force_exit;
}

static void cleanup_function(void)
{
	do_cleanup();
#ifdef HAVE__EXIT
	if (force_exit) {
		_exit(0);
	}
#endif
}

static void cleanup_function_ret(int retval)
{
	do_cleanup();
#ifdef HAVE__EXIT
	if (force_exit) {
		_exit(retval);
	}
#endif
}



#if defined(HAVE_SIGNAL) || defined(HAVE_SIGACTION)

typedef void (ggsighandler)(int);

typedef struct {
	int		  sig;
	ggsighandler     *oldhandler;
#ifdef HAVE_SIGACTION
	struct sigaction  oldsa;
#endif
} gg_siginfo;

#ifdef HAVE_SIGACTION
#define INITSIG(signam)	\
	{ signam,  SIG_ERR, }
#else
#define INITSIG(signam) \
	{ signam,  SIG_ERR }
#endif

static gg_siginfo siglist[] = {
#ifdef SIGHUP
	INITSIG(SIGHUP),
#endif
#ifdef SIGINT
	INITSIG(SIGINT),
#endif
#ifdef SIGQUIT
	INITSIG(SIGQUIT),
#endif
#ifdef SIGILL
	INITSIG(SIGILL),
#endif
#ifdef SIGTRAP
	INITSIG(SIGTRAP),
#endif
#ifdef SIGABRT
	INITSIG(SIGABRT),
#endif
#ifdef SIGBUS
	INITSIG(SIGBUS),
#endif
#ifdef SIGFPE
	INITSIG(SIGFPE),
#endif
#ifdef SIGSEGV
	INITSIG(SIGSEGV),
#endif
#ifdef SIGPIPE
	INITSIG(SIGPIPE),
#endif
#ifdef SIGALRM
	INITSIG(SIGALRM),
#endif
#ifdef SIGTERM
	INITSIG(SIGTERM),
#endif
#ifdef SIGSTKFLT
	INITSIG(SIGSTKFLT),
#endif
#ifdef SIGIO
	INITSIG(SIGIO),
#endif
#if defined(SIGPOLL) && (SIGPOLL != SIGIO)
	INITSIG(SIGPOLL),
#endif
#ifdef SIGXCPU
	INITSIG(SIGXCPU),
#endif
#ifdef SIGXFSZ
	INITSIG(SIGXFSZ),
#endif
#ifdef SIGVTALRM
	INITSIG(SIGVTALRM),
#endif
#ifdef SIGPROF
	INITSIG(SIGPROF),
#endif
#ifdef SIGPWR
	INITSIG(SIGPWR),
#endif
#ifdef SIGLOST
	INITSIG(SIGLOST),
#endif
#ifdef SIGUNUSED
	INITSIG(SIGUNUSED)
#endif
};

#define SIGLIST_LEN	sizeof(siglist)/sizeof(gg_siginfo)


static void sighandler(int signum)
{
	unsigned int i;
	ggsighandler *oldfunc = NULL;

	for (i = 0; i < SIGLIST_LEN; i++) {
		if (siglist[i].sig == signum) {
			if (siglist[i].oldhandler == SIG_IGN) {
				signal(signum, sighandler);
				return;
			}
			if (siglist[i].oldhandler != SIG_DFL) {
				oldfunc = siglist[i].oldhandler;
				break;
			}
		}
	}
	if (oldfunc) {
		oldfunc(signum);
	}
	fprintf(stderr, "Terminating on signal %d\n", signum);
	cleanup_function_ret(signum);
	exit(signum);
}


#ifdef HAVE_SIGACTION

static void setsa(struct sigaction *sa, ggsighandler *func)
{
	sa->sa_handler = func;
	sa->sa_flags = 0;
	sigemptyset(&sa->sa_mask);
}

static void unregister_sighandler(void)
{
	unsigned int i;

	for (i = 0; i < SIGLIST_LEN; i++) {
		struct sigaction sa;

		if (siglist[i].oldhandler == SIG_ERR) continue;
		if (sigaction(siglist[i].sig, NULL, &sa) != 0) continue;
		if (sa.sa_flags == 0 && sa.sa_handler == sighandler) {
			sigaction(siglist[i].sig, &siglist[i].oldsa, NULL);
		} else {
			/* Someone else has changed this signal action, so
			   we shouldn't touch it */
		}

		siglist[i].oldhandler = SIG_ERR;
	}
}		

static void register_sighandler(void)
{
	unsigned int i;

	for (i = 0; i < SIGLIST_LEN; i++) {
		if (sigaction(siglist[i].sig, NULL, &siglist[i].oldsa) != 0) {
			continue;
		}
		if (siglist[i].oldsa.sa_handler == SIG_DFL ||
		    siglist[i].oldsa.sa_handler == SIG_IGN) {
			struct sigaction sa;

			setsa(&sa, sighandler);
			if (sigaction(siglist[i].sig, &sa, NULL) != 0) {
				continue;
			}
			siglist[i].oldhandler = siglist[i].oldsa.sa_handler;
		}
	}
}

#else /* HAVE_SIGACTION */

static void unregister_sighandler(void)
{
	unsigned int i;

	for (i = 0; i < SIGLIST_LEN; i++) {
		ggsighandler *oldfunc;

		if (siglist[i].oldhandler == SIG_ERR) continue;
		oldfunc = signal(siglist[i].sig, siglist[i].oldhandler);
		if (oldfunc != sighandler) {
			/* Someone else has changed this signal handler, so
			   we shouldn't touch it */
			signal(siglist[i].sig, oldfunc);
		}
		siglist[i].oldhandler = SIG_ERR;
	}
}		

static void register_sighandler(void)
{
	unsigned int i;

	for (i = 0; i < SIGLIST_LEN; i++) {
		ggsighandler *oldfunc;

		oldfunc = signal(siglist[i].sig, sighandler);
		if (oldfunc != SIG_DFL &&
		    oldfunc != SIG_IGN) {
			/* If there's a sighandler registered already we don't
			   have to care */
			if (oldfunc != SIG_ERR) {
				signal(siglist[i].sig, oldfunc);
			}
			continue;
		}
		siglist[i].oldhandler = oldfunc;
	}
}
#endif /* HAVE_SIGACTION */

#else /* HAVE_SIGNAL || HAVE_SIGACTION */

#define register_sighandler() /* empty */
#define unregister_sighandler() /* empty */

#endif /* HAVE_SIGNAL || HAVE_SIGACTION */			

int ggRegisterCleanup(ggcleanup_func *func, void *arg)
{
	int ret = 0;
	funclist *newlist;

	ggLock(_gg_global_mutex);
	register_sighandler();
	if (!is_registered) {
		if (atexit(cleanup_function) != 0) {
			ret = GGI_EUNKNOWN;
			goto out;
		}
		is_registered = 1;
	}
	if ((newlist = malloc(sizeof(funclist))) == NULL) {
		ret = GGI_ENOMEM;
		goto out;
	}
	newlist->func = func;
	newlist->arg = arg;
	
	/* Insert first in list */
	newlist->next = firstfunc;
	firstfunc = newlist;

  out:
	ggUnlock(_gg_global_mutex);

	return ret;
}


int ggUnregisterCleanup(ggcleanup_func *func, void *arg)
{
	funclist *curr = firstfunc, *prev = NULL;

	if (func == currentfunc) {
		/* Don't unregister a function while it is being called */
		return 0;
	}
	ggLock(_gg_global_mutex);
	while (curr != NULL) {
		if (curr->func == func && curr->arg == arg) {
			if (curr == firstfunc) firstfunc = curr->next;
			else prev->next = curr->next;
			free(curr);
			if (firstfunc == NULL) unregister_sighandler();
			ggUnlock(_gg_global_mutex);
			return 0;
		}
		prev = curr;
		curr = curr->next;
	}

	ggUnlock(_gg_global_mutex);
	return GGI_ENOTALLOC;
}


void ggCleanupForceExit(void)
{
	force_exit = 1;
}
