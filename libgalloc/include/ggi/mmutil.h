/*
******************************************************************************

   mmutils.h: Header file for the mmutils mini-library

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

#include <sys/types.h>
#include <stdlib.h>
#include <stdint.h>

#ifndef RM_ALLOC_STEP
#define RM_ALLOC_STEP 16
#endif

#define RM_OK		0
#define RM_ENOMEM	-1

#ifdef DEBUG

#define RM_ASSERT(x)   \
        if (!(x))       \
                fprintf(stderr,"mmutils: assertion \"%s\" failed.\n", #x);
#else
#define RM_ASSERT(x)   do{}while(0)
#endif



/* An allocation "range", units defined by app. */
typedef struct {
	void *owner;    /* NULL means range marks end of list.  
			 * Otherwise usage of this field is up to the app. */
	size_t w, h;
	size_t align, stride;
	size_t start;
} *rm_range;

/* For slab management of range_t structures. */
typedef struct {
	rm_range range;
	int alloced;
} *rm_rangelist;

#define RM_OWNER(rangelist, idx)   rangelist->range[idx].owner
#define RM_W(rangelist, idx)       rangelist->range[idx].w
#define RM_H(rangelist, idx)       rangelist->range[idx].h
#define RM_ALIGN(rangelist, idx)   rangelist->range[idx].align
#define RM_STRIDE(rangelist, idx)  rangelist->range[idx].stride
#define RM_START(rangelist, idx)   rangelist->range[idx].start

#define RM_END(rangelist, idx) (RM_START(rangelist,idx) + RM_W(rangelist,idx))

/* Allocate a new, empty list of ranges.
 * A pointer to it is stored in *rangelist_ptr 
 */
int rm_init(rm_rangelist *rangelist_ptr);

/* Free a list of ranges.
 * *rangelist_ptr is set to NULL. 
 */
int rm_exit(rm_rangelist *rangelist_ptr);

/* Mark the range at index idx in the list as unused and groom the list. 
 */
int rm_remove(rm_rangelist rangelist, int idx);

/* Add a new range at the end of the list.
 * The index of the added range is returned, or a negative error code.
 * Don't set start != 0 unless you are adding an unmovable range.
 * Align should be > 0. 
 */
int rm_add(rm_rangelist rangelist, 
	   void *owner,
	   size_t w, size_t h,
	   size_t align, size_t stride,
	   size_t start);

#define RM_ALIGN_1D_BELOW(range, idx, end) \
((end > RM_W(range,idx)) ? \
(((end - RM_W(range,idx)) / RM_ALIGN(range,idx)) * RM_ALIGN(range,idx)) : 0)

/* Fits ranges in nc and j below max and perhaps above goal.
 * Ranges in nc are never altered.  If the goal can be met by
 * resizing any new (start == 0) ranges in j, that is done.
 * If the goal can be met with space to spare, tends to fragmentation
 * concerns.  Otherwise, if the goal cannot be met, fits as close
 * to goal as possible.  Return value of 0 means something went wrong.
 */
size_t rm_squish(size_t goal, size_t max, rm_rangelist nc, rm_rangelist j);

