/*
******************************************************************************

   rm.c: a generic 2D memory range manager (No 2D yet, just 1D)

   Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]
   Copyright (C) 2001 Brian S. Julin    [bri@calyx.com]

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

#include <ggi/internal/galloc.h>




int rm_init(rm_rangelist *rangelist_ptr)
{

        *rangelist_ptr = calloc(1, sizeof(**rangelist_ptr));

	if (*rangelist_ptr == NULL) return RM_ENOMEM;

	(*rangelist_ptr)->range = 
		calloc(RM_ALLOC_STEP, sizeof(*((*rangelist_ptr)->range)));

	if ((*rangelist_ptr)->range == NULL) { 
		free(*rangelist_ptr);
		*rangelist_ptr = NULL;
		return RM_ENOMEM;
	}	/* if */

	(*rangelist_ptr)->alloced = RM_ALLOC_STEP;

	return RM_OK;
}	/* rm_init */


int rm_exit(rm_rangelist *rangelist_ptr)
{
        free((*rangelist_ptr)->range);
	free(*rangelist_ptr);
	*rangelist_ptr = NULL;

	return RM_OK;
}	/* rm_exit */


int rm_remove(rm_rangelist rangelist, int idx)
{
	int idx2;

	idx2 = 0;
	while (RM_OWNER(rangelist,idx2) != NULL) {

		/* Mark our target as unused when we hit it. */
		if (idx2 == idx) RM_ALIGN(rangelist,idx2) = 0;

		/* Those with start == 0 are "new", indexes must not change. */
		if (RM_START(rangelist,idx2) == 0) {
			idx2++;
			continue;
		}	/* if */

		/* ranges with align == 0 are unused, so bubble towards end. */
		if (idx2 && RM_ALIGN(rangelist,idx2 - 1) == 0) {
	  		rangelist->range[idx2 - 1] = rangelist->range[idx2];
	  		RM_ALIGN(rangelist,idx2) = 0;
		}	/* if */

		idx2++;
	}	/* while */

	/* See if we now have an unused range now at the end of the list.
	   If so, notch back the end of list marker. */
	if (idx2 && RM_ALIGN(rangelist,idx2 - 1) == 0) 
		RM_OWNER(rangelist,idx2 - 1) = NULL;

	if ((idx2 + 1 + RM_ALLOC_STEP) > rangelist->alloced) {
		rm_range ptr;
		ptr = realloc(rangelist->range,
			      rangelist->alloced - RM_ALLOC_STEP);
		if (ptr != NULL) {
			rangelist->range = ptr;
			rangelist->alloced -= RM_ALLOC_STEP;
		}	/* if */
	}	/* if */

	return RM_OK;
}	/* rm_remove */


int rm_add(rm_rangelist rangelist, 
	   void *owner,
	   size_t w, size_t h,
	   size_t align, size_t stride,
	   size_t start)
{
	int idx;

	idx = 0;
	while (RM_OWNER(rangelist,idx) != NULL) {

		/* Those with start == 0 are "new", indexes must not change. */
		if (RM_START(rangelist,idx) == 0) {
			idx++;
			continue;
		}	/* if */

		/* ranges with align == 0 are unused, so bubble towards end. */
		if (idx && RM_ALIGN(rangelist,idx - 1) == 0) {
	  		rangelist->range[idx - 1] = rangelist->range[idx];
	  		RM_ALIGN(rangelist,idx) = 0;
		}	/* if */

		idx++;
	}	/* while */




	/* See if we now have an unused range now at the end of the list.
	   If so, use it. */
	if (idx && RM_ALIGN(rangelist,idx - 1) == 0) idx--;

	LIB_ASSERT(idx + 1 <= rangelist->alloced);
	if ((idx + 1) >= rangelist->alloced) {
		rm_range ptr;

		ptr = realloc(rangelist->range, 
			      rangelist->alloced + RM_ALLOC_STEP);
		if (ptr == NULL) return RM_ENOMEM;
		rangelist->range = ptr;
		rangelist->alloced += RM_ALLOC_STEP;
	}	/* if */

	RM_OWNER(rangelist,idx)		= owner;
	RM_W(rangelist,idx)		= w;
	RM_H(rangelist,idx)		= h;
	RM_ALIGN(rangelist,idx)		= align;
	RM_STRIDE(rangelist,idx)	= stride;
	RM_START(rangelist,idx)		= start;

	/* Terminate list. */
	RM_OWNER(rangelist,idx + 1) = NULL;

	return (idx);
}	/* rm_add */


static int rm_cmp_end(const void *a, const void *b)
{
	const rm_range aa = (rm_range) a;
	const rm_range bb = (rm_range) b;

	if ((aa->start + aa->w) > (bb->start + bb->w)) return 1;
	if ((aa->start + aa->w) < (bb->start + bb->w)) return -1;
	return 0;
}	/* rm_cmp_end */


static int rm_cmp_size_low(const void *a, const void *b)
{
	const rm_range aa = (rm_range) a;
	const rm_range bb = (rm_range) b;

	if (bb->w > aa->w) return 1;
	if (bb->w < aa->w) return -1;
	return 0;
}	/* rm_cmp_size_low */


/* Implements the range manager algorithm. 
 */
size_t rm_squish(size_t goal, size_t max, rm_rangelist nc, rm_rangelist j)
{
        int idx, num_j, num_nc;
	int flag;
	size_t acheived, last, bottom;

	/* Make a pass through the nc list and gather some data. */
	idx = 0;
	flag = 0; /* used to see if we need to sort */
	last = 0;
	acheived = goal;
	while (RM_OWNER(nc, idx) != NULL) {
		size_t end;
		if (RM_START(nc, idx) < goal) {
			if (RM_START(nc, idx) < acheived) 
				acheived = RM_START(nc, idx);
			RM_ASSERT("This shouldn't happen\n");
		}	/* if */
		end = RM_END(nc,idx);
		if (end > max) {
			RM_ASSERT("This definitely shouldn't happen\n");
			return 0;
		}	/* if */
		if (end < last) flag = 1;
		last = end;
		idx++;
	}	/* while */ 
	num_nc = idx;	/* Now we know how many nc range_t's there are. */

	if (flag) {	/* we want nc to be sorted by ending address. */
		qsort(nc->range, num_nc, sizeof(*(nc->range)), rm_cmp_end);
	}	/* if */

	/* Make a pass through j and gather some info. */
	idx = 0;
	flag = 0; /* used to see if we need to sort */
	last = RM_W(j, 0);
	bottom = RM_START(nc, 0);
	while ((RM_START(j,idx) != 0) && (RM_OWNER(j,idx) != NULL)) {
		if (RM_W(j,idx) < last) flag = 1;
		if (RM_ALIGN(j,idx) == 0) {
		  /* An unused resource.  Setting w=0 will cause
		     it to be sorted out to the top and not to 
		     affect the allocation. */
		  RM_W(j,idx) = 0;
		}	/* if */
		else if (RM_START(nc, idx) < bottom) 
			bottom = RM_START(nc, idx);
		idx++;
	}	/* while */ 
	num_j = idx;

	if (flag) {	/* we want j sorted by size, descending. */
		qsort(j->range, idx, sizeof(*(j->range)), rm_cmp_size_low);
	}	/* if */

	/* See if we can just get away with adding the new range_t's
	   without moving the old ones in j around or going below the
	   goal. */

	/* Braindead first fit algorithm. */
	idx = num_j;
	while (RM_OWNER(j,idx) != NULL) {
		size_t gaptop;
		int idx2;
		
		/* Find gaps in nc, starting at the maximum. */
		idx2 = num_nc - 1;
		gaptop = max;
		flag = 0; /* used to detect no-fit condition */
		while (idx2 >= 0) {
			int idx3;
			size_t gaptop2;

			if (RM_END(nc,idx2) == gaptop) { 
			  /* No gap. */
			  gaptop = RM_START(nc,idx2);
			  continue;
			}
		
			/* Found a gap, but prior ranges in juggle may 
			 * already be here. How big is the gap, really? */
			idx3 = 0;
			gaptop2 = gaptop;
			while (idx3 < idx) {
				if (RM_START(j,idx3) >= RM_END(nc, idx2) 
				    && RM_START(j,idx3) < gaptop2) {
					gaptop2 = RM_START(j,idx3);
				}
				idx3++;
			}
			/* Note that the above part wastes the unaligned space;
			 * It will only be reused after a resource has been
			 * set (and is thus in nc.) */

			/* Will the range fit in, including alignment? */
			if (RM_ALIGN_1D_BELOW(j,idx,gaptop2) > 
			    RM_END(nc, idx2)) { 
		        	/* Yes.  So put it there. */
				RM_START(j,idx) = gaptop = 
				  RM_ALIGN_1D_BELOW(j,idx,gaptop2);
				flag = 1;
				break;
			}
			/* No.  Find and try the next gap. */
			gaptop = RM_START(nc,idx2);
			idx2--;
		}
		if (flag == 0) {
			int idx3;
			/* We haven't fit it yet, so we see if we can fit it 
			 * below everything else, but above the goal. */
			/* Prior ranges in juggle may already be here, so
			 * we must find the lowest endpoint. */
			idx3 = 0;
			while (idx3 < idx) {
				if (RM_START(j,idx3) < bottom)
					bottom = RM_START(j,idx3);
				idx3++;
			}
			RM_START(j,idx) = RM_ALIGN_1D_BELOW(j,idx,bottom);
			bottom = RM_START(j,idx);
			flag = (bottom >= acheived);
		}
		if (!flag) break; /* We'll be needing to juggle. */
		idx++;
	}

        if (flag) return(acheived);

	/* Now we shake j up and down to get the peices to settle. */

	/* Braindead first-fit algorithm. */
	idx = 0;
	while (idx < num_j) {
		size_t gaptop;
		int idx2;
		
		/* Find gaps in nc, starting at the maximum. */
		idx2 = num_nc - 1;
		gaptop = max;
		flag = 0; /* used to detect no-fit condition */
		while (idx2 >= 0) {
			int idx3;
			size_t gaptop2;
			
			if (RM_END(nc, idx2) == gaptop) { 
				/* No gap. */
				gaptop = RM_START(nc,idx2);
				continue;
			}

			/* Found a gap, but prior ranges in juggle may 
			 * already be here. How big is the gap, really? */
			idx3 = 0;
			gaptop2 = gaptop;
			while (idx3 < idx) {
				if (RM_START(j,idx3) >= RM_END(nc, idx2) 
				    && RM_START(j,idx3) < gaptop2) {
					gaptop2 = RM_START(j,idx3);
				}
				idx3++;
			}

			/* Will the range fit in, including alignment? */
			if (RM_ALIGN_1D_BELOW(j,idx,gaptop2) >
			    RM_END(nc, idx2)) { 
				/* Yes.  So put it there. */
				RM_START(j,idx) = gaptop = 
				  RM_ALIGN_1D_BELOW(j,idx,gaptop2);
				flag = 1;
				break;
			}
			/* No, find the next gap. */
			gaptop = RM_START(nc,idx2);
			idx2--;
		}
		if (flag == 0) {
			int idx3;

			/* We haven't fit it yet, so we fit it at the 
			   beginning of the list, even if we cannot meet
			   or goal as a result. */
			/* Prior ranges in juggle may already be here, so
			   we must find the lowest endpoint. */
			idx3 = 0;
			bottom = RM_START(nc, 0);
			while (idx3 < idx) {
				if (RM_START(j,idx3) < bottom) 
					bottom = RM_START(j,idx3);
				idx3++;
			}
			RM_START(j,idx) = RM_ALIGN_1D_BELOW(j,idx,bottom);
			bottom = RM_START(j,idx);
			if (bottom < acheived) acheived = bottom;	
			if (bottom != 0) flag = 1;
		} 
		/* We haven't even fit the old resources above 0, nevermind
		   the goal -- we should have been able to do at least that! */
		LIB_ASSERT(acheived != 0);
		if (acheived == 0) return 0;
		idx++;
	}

	/* Now, as further evidence of our lack of capacity for
	   critical thought, we will try again to just add the
	   new resources, and simply give up if they do not fit. */

	/* Braindead first fit algorithm. */
	idx = num_j;
	last = 0;
	while (RM_OWNER(j,idx) != NULL) {
		size_t gaptop;
		int idx2;
		
		/* Find gaps in nc, starting at the maximum. */
		idx2 = num_nc - 1;
		gaptop = max;
		flag = 0; /* used to detect no-fit condition */
		while (idx2 >= 0) {
			int idx3;
			size_t gaptop2;
			
			if (RM_END(nc,idx2) == gaptop) { 
				/* No gap. */
				gaptop = RM_START(nc,idx2);
				continue;
			}

			/* Found a gap, but prior ranges in juggle may 
			   already be here. How big is the gap, really? */
			idx3 = 0;
			gaptop2 = gaptop;
			while (idx3 < idx) {
				if (RM_START(j,idx3) >= RM_END(nc, idx2) 
				    && RM_START(j,idx3) < gaptop2) {
					gaptop2 = RM_START(j,idx3);
				}
				idx3++;
			}
			
			/* Will the range fit in, including alignment? */
			if (RM_ALIGN_1D_BELOW(j,idx,gaptop2) >
			    RM_END(nc, idx2)) { 
				/* Yes.  So put it there. */
				RM_START(j,idx) = gaptop = 
				  RM_ALIGN_1D_BELOW(j,idx,gaptop2);
				flag = 1;
				break;
			}
			/* No.  But check if this might be the biggest 
			   available gap we've encountered so far. */
			if ((((RM_END(nc,idx2) + RM_ALIGN(j,idx))/
			      RM_ALIGN(j,idx)) * RM_ALIGN(j,idx)) < gaptop2) {
			  
			  if ((gaptop2 - 
			       (((RM_END(nc,idx2) + RM_ALIGN(j,idx))/
				 RM_ALIGN(j,idx)) * RM_ALIGN(j,idx))) > last) {
			    last = 
			      (gaptop2 - 
			       (((RM_END(nc, idx2) + RM_ALIGN(j,idx))/
				 RM_ALIGN(j,idx)) * RM_ALIGN(j,idx)));
			    RM_START(j,idx) = 
			      ((RM_END(nc,idx2) + RM_ALIGN(j,idx))/
			       RM_ALIGN(j,idx)) * RM_ALIGN(j,idx);
			  }
			  
			}
			/* Try the next gap. */
			gaptop = RM_START(nc,idx2);
			idx2--;
		}
		if (flag == 0) {
			int idx3;
			/* We haven't fit it yet, so we see if we can fit it 
			   below everything else, but above the goal. */
			/* Prior ranges in juggle may already be here, so
			   we must find the lowest endpoint. */
			idx3 = 0;
			while (idx3 < idx) {
				if (RM_START(j,idx3) < bottom) 
				  bottom = RM_START(j,idx3);
				idx3++;
			}
			/* Will the range fit in, including alignment? */
			if (RM_ALIGN_1D_BELOW(j,idx,bottom) > acheived) { 
			  /* Yes.  So put it there. */
			  RM_START(j,idx) = gaptop = 
			    RM_ALIGN_1D_BELOW(j,idx,bottom);
			  flag = 1;
			  break;
			}
			/* No.  But check if this might be the biggest 
			   available gap we've encountered so far. */
			if (((acheived + RM_ALIGN(j,idx))/
			     RM_ALIGN(j,idx)) * RM_ALIGN(j,idx) < bottom) {
			  
			  if ((bottom - 
			       ((acheived + RM_ALIGN(j,idx))/
				RM_ALIGN(j,idx)) * RM_ALIGN(j,idx)) > last) 
			    {
			      last = 
				(bottom - 
				 ((acheived + RM_ALIGN(j,idx))/
				  RM_ALIGN(j,idx)) * RM_ALIGN(j,idx));
			      RM_START(j,idx) = 
				(acheived + RM_ALIGN(j,idx))/
				RM_ALIGN(j,idx) * RM_ALIGN(j,idx);
			    } /* if */
			}	/* if */
		}	/* if */
		if (flag == 0) break; /* Go for the consolation prize. */
		idx++;
	}	/* while */

	if (flag == 0) { /* Consolation prize. */
		flag = 1;
		/* Resize the last checked resource to fit. */
		RM_W(j,idx) = last;
		/* Zero the rest of the range start points after that, 
		 * to indicate failure. */
		idx++;
		while(RM_OWNER(j,idx) != NULL) {
		        flag = 0;
			RM_START(j,idx) = 0;
			idx++;
		}	/* while */
	}	/* if */
	return (flag ? acheived : 0);


	/* TODO: replace the above with something worth 300 lines of code. */

	/* TODO: If everything fits above goal with room to spare, 
	 * then use the spare space to protect against fragmentation when 
	 * resources are released.
	 */

}	/* rm_squish */




/* The rest is GGI/Galloc-specific */


/* The function will fit nochange and juggle into the spare space left
 * over from frame, without moving any of the ranges in nochange, but 
 * it is free to move the ones in juggle.
 *
 * w, h, stride, align, address are all adjusted before calling so that 
 * all the entries are using the same units, be they pixels, bytes, 
 * words, etc.  Usually we will store the start address in the resource 
 * and throw the rest away, after using it to set some of the properties, 
 * (it can be deduced back from the properties.)
 * 
 * Really, this does special processing for frame, and for the data
 * structure, and then calls rm_squish, which is the meat of the
 * algorithm.
 */

int ggiGArm_check(rm_rangelist frame, 
		  rm_rangelist nochange,
		  rm_rangelist juggle)
{
	size_t max, goal, best;
	int idx = 0, res = 0;

	idx = 0;
	while (RM_START(juggle,idx) != 0) idx++;
	if (RM_OWNER(juggle,idx) == NULL) {
		/* We went to the end without finding a "new" range, 
		 * so it is the frame that has changed.
		 */
		res = -1;
	} else {
		res = idx;
	}	/* if */


	/* Find the upper limit. */
	idx = 0;
	while (RM_OWNER(frame,idx) != NULL) {
		if (RM_END(frame, idx) == SIZE_MAX) {
			/* This is the range that blocks off the area
			 * beyond the end of the MMIO area.
			 */
			max = RM_START(frame, idx);
		}	/* if */
		idx++;
	}	/* while */

	/* The nochange resources MUST be under that limit. */
	idx = 0;
	while (RM_OWNER(nochange,idx) != NULL) {
		LIB_ASSERT(RM_END(nochange,idx) <= max);
		if (RM_END(nochange,idx) > max) return -2;
		idx++;
	}	/* while */

	/* We could sort the nochange list (except for the "new" resources
	 * in juggle) here in order to improve efficiency of rm_squish.
	 */
	goal = 0;
	if (res == -1) {
		/* If the frame is the new resource, we try to maximize
		 * it by setting the goal to the lowest start point in
		 * nochange.
		 */
		idx = 0;
		while (RM_START(nochange,idx) != 0) {
			if ((goal == 0) || (goal > RM_START(nochange,idx))) {
				goal = RM_START(nochange,idx);
			}	/* if */
			idx++;
		}	/* while */

	} else {
		/* Otherwise we set the goal to the end of the frame, which 
		 * may result in better fragmentation-proofing of the squish,
		 * once we have an implementation of rm_squish that is worth
		 * a hill of beans, that is.
		 */
		idx = 0;
		while (RM_OWNER(frame,idx) != NULL) {
			if (RM_START(frame,idx) == 0) {
				/* This is the range that defines the main fb
				 * area from 0 to the end of the virtual
				 * drawing area.
				 */
				goal = RM_W(frame,idx);
			}	/* if */
			idx++;
		}	/* while */
	}	/* if */  

	/* All righty.  Now we have a max, and a goal below which
	 * squish will try not to go.  So now the problem reduces to 
	 * pure math, more or less.
	 */
	goal = rm_squish(goal, max, nochange, juggle);

	/* Now we deal with the results. */
	if (res == -1) {
		idx = 0;
		while (RM_OWNER(frame,idx) != NULL) {
			if (RM_START(frame,idx) == 0) {
				/* This is the range that defines the
				 * main fb area from 0 to the end of the
				 * virtual drawing area.
				 */
				if (RM_W(frame,idx) > goal)
					RM_W(frame,idx) = goal;
			}	/* if */
			idx++;
		}	/* while */
	}	/* if */

	return res;
}	/* rm_check */
