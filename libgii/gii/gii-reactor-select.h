/* $Id$
******************************************************************************

   select(2)-based implementation for libgii
 
   Copyright (C) 2005      Eric Faurot		[eric.faurot@gmail.com]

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

/* included from "gii-internal.h" */



enum {
	REACTION_NONE  = 0,
	REACTION_FD,
	REACTION_TIMER,
	REACTION_SIGNAL,
	REACTION_HANDLE,
};


struct gii_reaction_fd {
	int fd;
#define GII_FD_READ    1
#define GII_FD_WRITE   2
#define GII_FD_EXCEPT  4
	int mode;
};

struct gii_reaction_timer {
	unsigned msec;  /* timeout   */
	struct timeval at;
};

struct gii_reaction_signal {
	int sig;
};

#ifndef __WIN32__
#define HANDLE int
#endif

struct gii_reaction_handle {
	HANDLE handle;
};

struct gii_reaction {
	int                type;
	struct gii_source *src;
	uint32            *nerve; /* user slot for event notification */
	
	GG_LIST_ENTRY(gii_reaction) r_src;
	GG_LIST_ENTRY(gii_reaction) r_inp;
	
	union {
		struct gii_reaction_fd     fd;
		struct gii_reaction_timer  timer;
		struct gii_reaction_signal signal;
		struct gii_reaction_handle handle;
	};
};

struct gii_reactor {
	/* registered reactions, organized by type */
	
	GG_LIST_HEAD(,gii_reaction) r_fds;
	GG_LIST_HEAD(,gii_reaction) r_timers;
	
	int        maxfd;
	fd_set     rfds;
	fd_set     wfds;
	fd_set     efds;
};

struct gii_reactions {
	int seen; /* set to the number of reactions that were triggered */
	
	GG_LIST_HEAD(,gii_reaction) rcts;
	
};


#define FIRST_SOURCE_REACTION(src) \
            GG_LIST_FIRST(&src->impl.reactions.rcts)
#define FOREACH_SOURCE_REACTION(src, rea) \
            GG_LIST_FOREACH(rea,&src->impl.reactions.rcts,r_src)
#define ADD_SOURCE_REACTION(src, rea) \
            GG_LIST_INSERT_HEAD(&src->impl.reactions.rcts,rea,r_src)
#define REM_SOURCE_REACTION(src, rea) \
            GG_LIST_REMOVE(rea,r_src)

#define FOREACH_INPUT_FD(inp, rea) \
            GG_LIST_FOREACH(rea,&((inp)->reactor.r_fds),r_inp)
#define ADD_INPUT_FD(inp, rea) \
            GG_LIST_INSERT_HEAD(&((inp)->reactor.r_fds),rea,r_inp)
#define REM_INPUT_FD(inp, rea) \
            GG_LIST_REMOVE(rea,r_inp)



/* 
 * Use LIST, because we often need to remove random elements to
 * reschedule then later.
 */
#define FOREACH_INPUT_TIMER(inp, rea) \
            GG_LIST_FOREACH(rea,&((inp)->reactor.r_timers),r_inp)
#define FIRST_INPUT_TIMER(inp) \
            GG_LIST_FIRST(&((inp)->reactor.r_timers))
#define ADD_INPUT_TIMER_FIRST(inp, rea) \
            GG_LIST_INSERT_HEAD(&((inp)->reactor.r_timers),rea,r_inp)
#define ADD_INPUT_TIMER_AFTER(inp, rea, ref) \
            GG_LIST_INSERT_AFTER(ref,rea,r_inp)
#define ADD_INPUT_TIMER_BEFORE(inp, rea, ref) \
            GG_LIST_INSERT_BEFORE(ref,rea,r_inp)
#define REM_INPUT_TIMER(inp, rea) \
            GG_LIST_REMOVE(rea,r_inp)
#define NEXT_INPUT_TIMER(rea) \
            GG_LIST_NEXT(rea,r_inp)
