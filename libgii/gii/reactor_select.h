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

struct gii_reaction_fd {
	int fd;
	int mode;
};

struct gii_reaction_timer {
	unsigned msec;  /* timeout   */
	struct timeval at;
};

struct gii_reaction {
	int                type;
	struct gii_source *src;
	uint32_t          *nerve; /* user slot for event notification */
	
	GG_LIST_ENTRY(gii_reaction) r_src;
	GG_LIST_ENTRY(gii_reaction) r_inp;
	
	union _gii_reaction_any {
		struct gii_reaction_fd     fd;
		struct gii_reaction_timer  timer;
	} r;
};

struct gii_reactor_inp {
	
	/* registered reactions, organized by type */
	
	GG_LIST_HEAD(,gii_reaction) r_fds;
	GG_LIST_HEAD(,gii_reaction) r_timers;
	
	int        maxfd;
	fd_set     rfds;
	fd_set     wfds;
	fd_set     efds;
};

struct gii_reactor_src {
	GG_LIST_HEAD(,gii_reaction) rcts;  /* list for this source */
	
	int seen; /* number of reactions that were triggered */
};


#define FIRST_SOURCE_REACTION(src) \
            GG_LIST_FIRST(&src->impl.reactor.rcts)
#define FOREACH_SOURCE_REACTION(src, rea) \
            GG_LIST_FOREACH(rea,&src->impl.reactor.rcts,r_src)
#define ADD_SOURCE_REACTION(src, rea) \
            GG_LIST_INSERT_HEAD(&src->impl.reactor.rcts,rea,r_src)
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
