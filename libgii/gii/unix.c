/* $Id$
******************************************************************************

   LibGII core - Unix specific stuff.

   Copyright (C) 1998 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1999 Marcus Suneberg	[marcus@ggi-project.org]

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

#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>

#include <ggi/internal/gii.h>
#include <ggi/gii-unix.h>


#define GII_POLLINTERVAL 10000	/* Poll in 10ms intervals */


/*
  Helper functions
*/

static inline int
sub_tv_diff(struct timeval *timeout, struct timeval *origtv)
{
	struct timeval new;

	gettimeofday(&new, NULL);
	timeout->tv_usec -=
		(new.tv_usec - origtv->tv_usec);
	timeout->tv_sec -=
		(new.tv_sec - origtv->tv_sec);
	if (timeout->tv_usec > 1000000) {
		timeout->tv_usec -= 1000000;
		timeout->tv_sec++;
	} else {
		if (timeout->tv_usec < 0) {
			timeout->tv_usec += 1000000;
			timeout->tv_sec--;
		}
		if (timeout->tv_sec < 0) {
			/* Time is up, set to zero */
			timeout->tv_sec = 0;
			timeout->tv_usec = 0;
			return 1;
		}
	}
	*origtv = new;
	
	return 0;
}


static inline int
gii_select(int n, fd_set *readfds, fd_set *writefds, fd_set *exceptfds,
	   struct timeval *timeout, struct timeval *origtv)
{
	struct timeval tmptv, *ptmptv;
	int selectret;

	if (timeout) {
		/* We need to use a copy ... */
		tmptv = *timeout;
		ptmptv = &tmptv;
	} else {
		ptmptv = NULL;
	}
	selectret = select(n, readfds, writefds, exceptfds, ptmptv);

	if (timeout) {
		if (selectret != 0) {
			int err = errno;
			sub_tv_diff(timeout, origtv);
			errno = err;
		} else {
			timeout->tv_sec = timeout->tv_usec = 0;
		}
	}

	return selectret;
}
	

static int
fill_fdsets(gii_input *inp, fd_set *giifds, fd_set *allfds, int *haspolled)
{
	struct gii_input *curr;
	fd_set	hlpfd;
	int i, max;
	
	GIIDPRINT_EVENTS("fill_fdsets %p.\n", inp);
	FD_ZERO(giifds);
	max = 0;
	*haspolled = 0;

	if (!(curr=inp)) return 0;

	do {
		if (curr->flags & GII_FLAGS_HASPOLLED) {
			*haspolled = 1;
		}

		if (curr->GIIgetselectfdset) {
			int xx = curr->GIIgetselectfdset(curr, &hlpfd);

			for (i = 0; i < xx; i++)
				if (FD_ISSET(i, &hlpfd)) {
					GIIDPRINT_EVENTS("Found fd: %d in: %p\n",
						      i, curr);
					FD_SET(i, giifds);
					if (allfds) {
						FD_SET(i, allfds);
					}
				}
			if (xx > max) max=xx;
		}
		curr = curr->next;

	} while(curr != inp);	/* looped through once. */
	return max;
}


/*
  giiEventPoll()
*/

gii_event_mask
giiEventPoll(gii_input *inp, gii_event_mask mask, struct timeval *timeout)
{
	struct timeval origtv;
	int	maxallfd, haspolled;
	gii_event_mask	tmpmask;
	fd_set	allfds;
	fd_set	fdcopyall;

	/* Do we have something already queued ? */
	tmpmask = (mask & inp->queue->seen);
	if (tmpmask) {
		return tmpmask;
	}
	        
	if (timeout && (timeout->tv_usec != 0 || timeout->tv_sec != 0)) {
		gettimeofday(&origtv, NULL);
	}

	/* Give the sources a try. */
	tmpmask = _giiPollall(inp, mask);
	if (tmpmask) {
		return tmpmask;
	}

	/* Catch common case, avoid underflow and select() */
	if (timeout && timeout->tv_sec == 0 && timeout->tv_usec == 0) {
		return 0;
	}

	maxallfd = fill_fdsets(inp, &allfds, NULL, &haspolled);
	
	fdcopyall = allfds;

	if (!haspolled) {
		/* No polled drivers - good! So we just select() */

		if (maxallfd <= 0) {
			/* Nothing here at all ... */
			return 0;
		}
		while (1) {
			struct timeval tmptv, *ptmptv;
			int selectret;

			if (timeout) {
				/* We need to use a copy ... */
				tmptv = *timeout;
				ptmptv = &tmptv;
			} else {
				ptmptv = NULL;
			}
			selectret = select(maxallfd, &allfds, NULL, NULL,
					   ptmptv);
			if (selectret == 0) {
				/* Time is up */
				if (timeout) {
					timeout->tv_sec = timeout->tv_usec = 0;
				}
				return 0;
			} else if (selectret < 0) {
				/* Error */
				if (timeout) {
					sub_tv_diff(timeout, &origtv);
				}
				continue;
			}

			/* Give the sources a try. */
			tmpmask = _giiPollall(inp, mask);
			
			if ((timeout && sub_tv_diff(timeout, &origtv)) ||
			    tmpmask) {
				return tmpmask;
			}

			/* No wanted events, so we keep on looping until we
			   time out.
			   fdset are most probably corrupted now, so we have
			   to restore the copy */
			allfds = fdcopyall;
		}
	}

	/* We have polled drivers, so we have to split the select and
	   poll at regular intervals. */
	while (1) {
		struct timeval tv;
		int selectret, real_timeout;

		if (timeout && timeout->tv_sec == 0 &&
		    timeout->tv_usec < GII_POLLINTERVAL) {
			tv = *timeout;
			real_timeout = 1;
		} else {
			tv.tv_sec  = 0;
			tv.tv_usec = GII_POLLINTERVAL;
			real_timeout = 0;
		}

		selectret = select(maxallfd, &allfds, NULL, NULL, &tv);
		
		if (real_timeout && selectret == 0) {
			/* Time is up */
			if (timeout) {
				timeout->tv_sec = timeout->tv_usec = 0;
			}
			return 0;
		}
		if (selectret < 0) {
			/* Error */
			if (timeout) {
				sub_tv_diff(timeout, &origtv);
			}
			continue;
		}

		/* Time is up or we have something */
		tmpmask = _giiPollall(inp, mask);
		
		if ((timeout && sub_tv_diff(timeout, &origtv)) ||
		    tmpmask) {
			return tmpmask;
		}
		
		/* No wanted events, so we keep on looping until we
		   time out.
		   fdset are most probably corrupted now, so we have
		   to restore the copy */
		allfds = fdcopyall;
	}

	/* Never reached, but makes compilers happy */
	return 0;
}


/*
  giiEventSelect()
*/

int giiEventSelect(gii_input *inp, gii_event_mask *mask, int n,
		   fd_set *readfds, fd_set *writefds, fd_set *exceptfds,
		   struct timeval *timeout)
{
	struct timeval origtv;
	int	maxgiifd, maxallfd, haspolled;
	fd_set	giifds;
	gii_event_mask	tmpmask;
	fd_set	allfds;
	fd_set	fdcopyall, fdcopyread, fdcopywrite, fdcopyexcept;

	if (mask == NULL || *mask == 0) {
		if (timeout) {
			if (timeout->tv_usec != 0 || timeout->tv_sec != 0) {
				gettimeofday(&origtv, NULL);
			}
		}
		return gii_select(n, readfds, writefds, exceptfds,
				  timeout, &origtv);
	}

	/* Do we have something already queued ? */
	tmpmask = (*mask & inp->queue->seen);
	if (tmpmask) {
		*mask = tmpmask;
		return 0;
	}
	        
	if (timeout && (timeout->tv_usec != 0 || timeout->tv_sec != 0)) {
		gettimeofday(&origtv, NULL);
	}

	/* Give the sources a try. */
	tmpmask = _giiPollall(inp, *mask);
	if (tmpmask) {
		*mask = tmpmask;
		return 0;
	}

	/* Catch common case, avoid underflow and select() */
	if (timeout && timeout->tv_sec == 0 && timeout->tv_usec == 0) {
		*mask = 0;
		return select(n, readfds, writefds, exceptfds, timeout);
	}

	allfds = fdcopyread = *readfds;
	maxgiifd = fill_fdsets(inp, &giifds, &allfds, &haspolled);
	
	if (maxgiifd > n) {
		maxallfd = maxgiifd;
	} else {
		maxallfd = n;
	}

	fdcopyall = allfds;
	fdcopywrite = *writefds;
	fdcopyexcept = *exceptfds;

	if (!haspolled) {
		/* No polled drivers - good! So we just select() */

		if (maxallfd <= 0) {
			/* Nothing here at all ... */
			return 0;
		}
		while (1) {
			struct timeval tmptv, *ptmptv;
			int selectret, poll_for_gii_events, matched_fds, i;

			if (timeout) {
				/* We need to use a copy ... */
				tmptv = *timeout;
				ptmptv = &tmptv;
			} else {
				ptmptv = NULL;
			}
			selectret = select(maxallfd, &allfds, writefds,
					   exceptfds, ptmptv);
			if (selectret == 0) {
				/* Time is up */
				*mask = 0;
				if (timeout) {
					timeout->tv_sec = timeout->tv_usec = 0;
				}
				return 0;
			} else if (selectret < 0) {
				/* Error */
				*mask = 0;
				if (timeout) {
					int err = errno;
					sub_tv_diff(timeout, &origtv);
					errno = err;
				}
				return -1;
			}

			poll_for_gii_events = 0;
			matched_fds = selectret;
			for (i = 0; i < maxallfd && matched_fds; i++) {
				if (FD_ISSET(i, &allfds)) {
					if (FD_ISSET(i, &giifds) &&
					    ! FD_ISSET(i, &fdcopyread)) {
						/* fd belongs to gii source */
						poll_for_gii_events = 1;
						selectret--;
					} else {
						/* fd was passed by app */
						FD_SET(i, readfds);
					}
					/* Keeping track of this should improve
					   performance for the average
					   application... */
					matched_fds--;
				}
			}
			
			if (poll_for_gii_events) {
				/* Give the sources a try. */
				tmpmask = _giiPollall(inp, *mask);
			} else {
				tmpmask = 0;
			}
			
			if ((timeout && sub_tv_diff(timeout, &origtv)) ||
			    tmpmask || selectret) {
				*mask = tmpmask;
				return selectret;
			}

			/* None of the application specified fds matched, and
			   no wanted events, so we keep on looping until we
			   time out.
			   fdsets are most probably corrupted now, so we have
			   to restore the copies */
			allfds = fdcopyall;
			*writefds = fdcopywrite;
			*exceptfds = fdcopyexcept;
		}
	}

	/* We have polled drivers, so we have to split the select and
	   poll at regular intervals. */
	while (1) {
		struct timeval tv;
		int selectret, real_timeout, matched_fds, i;

		if (timeout && timeout->tv_sec == 0 &&
		    timeout->tv_usec < GII_POLLINTERVAL) {
			tv = *timeout;
			real_timeout = 1;
		} else {
			tv.tv_sec  = 0;
			tv.tv_usec = GII_POLLINTERVAL;
			real_timeout = 0;
		}

		selectret = select(maxallfd, &allfds, writefds,
				   exceptfds, &tv);
		
		if (real_timeout && selectret == 0) {
			/* Time is up */
			*mask = 0;
			if (timeout) {
				timeout->tv_sec = timeout->tv_usec = 0;
			}
			return 0;
		}
		if (selectret < 0) {
			/* Error */
			*mask = 0;
			if (timeout) {
				int err = errno;
				sub_tv_diff(timeout, &origtv);
				errno = err;
			}
			return -1;
		}

		/* Time is up or we have something */
		matched_fds = selectret;
		for (i = 0; i < maxallfd && matched_fds; i++) {
			if (FD_ISSET(i, &allfds)) {
				if (FD_ISSET(i, &giifds) &&
				    ! FD_ISSET(i, &fdcopyread)) {
					/* fd belongs to gii source */
					selectret--;
				} else {
					/* fd was passed by app */
					FD_SET(i, readfds);
				}
				/* Keeping track of this should improve
				   performance for the average
				   application... */
				matched_fds--;
			}
		}
		
		tmpmask = _giiPollall(inp, *mask);
		
		if ((timeout && sub_tv_diff(timeout, &origtv)) ||
		    tmpmask || selectret) {
			*mask = tmpmask;
			return selectret;
		}
		
		/* None of the application-specified fds matched, and no
		   wanted events, so we keep on looping until we time out.
		   fdsets are most probably corrupted now, so we have
		   to restore the copies */
		allfds = fdcopyall;
		*writefds = fdcopywrite;
		*exceptfds = fdcopyexcept;
	}

	/* Never reached, but makes compilers happy */
	return 0;
}
