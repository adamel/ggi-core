/*
******************************************************************************

   mmutils.c:  A reusable mini-library with some pretty handy utilities:
   
   1) a generic 2D memory range manager (No 2D yet, just 1D)
   2) a "batch operation" core

   Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]
   Copyright (C) 2001 Brian S. Julin    [bri@calyx.com]
   Copyright (C) 2001 Eric Faurot       [eric.faurot@info.unicaen.fr]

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

#include <ggi/mmutil.h>
#include <string.h>


/*****************************************************************************
 * Range Manager
 */
//#define MYREALLOC(a,b) realloc(a,b);  printf("reallocated : %i\n",b);
#define MYREALLOC(a,b) realloc(a,b);

#define DEBUG_CHUNK_USE
// #define DEBUG_CHUNK_INSERT

/*****************************************************************************
 * Chunks
 */
int rm_chunk_init(rm_chunk_list_t ** cl, size_t size) {
	
	*cl = calloc(1, sizeof(**cl));
	
	if (*cl == NULL) return RM_ENOMEM;
	
	(*cl)->chunk=
		calloc(RM_ALLOC_STEP, sizeof(*((*cl)->chunk)));
	
	if ((*cl)->chunk == NULL) { 
		free(*cl);
		*cl = NULL;
		return RM_ENOMEM;
	}
	
	(*cl)->allocated = RM_ALLOC_STEP;
	(*cl)->count = 1;
	(*cl)->chunk[0].offset=0;
	(*cl)->chunk[0].length=size;
	(*cl)->size=size;
	
	return RM_OK;
}

int rm_chunk_exit(rm_chunk_list_t ** cl)
{
        free((*cl)->chunk);
	free(*cl);
	*cl = NULL;
	
	return RM_OK;
}

/**
 * Inserts a chunk at index idx.
 */
static int rm_chunk_insert(rm_chunk_list_t * cl, int idx,size_t s, size_t w) {
#ifdef DEBUG_CHUNK_INSERT
	printf("inserting chunk (%i,%i) at index %i. %i chunk(s) moved forward.\n",s,w,idx,cl->count-idx);
#endif
	if(cl->allocated==cl->count) {
		rm_chunk_t * ptr;
		ptr = MYREALLOC(cl->chunk,
			      sizeof(*cl->chunk)*(cl->allocated + RM_ALLOC_STEP));
		if(ptr==NULL) return RM_ENOMEM;
		cl->chunk = ptr;
		cl->allocated += RM_ALLOC_STEP;
	}
       	memmove(&(cl->chunk[idx+1]),&(cl->chunk[idx]),sizeof(*(cl->chunk))*(cl->count-idx));
	CHK_START(cl,idx)=s;
	CHK_WIDTH(cl,idx)=w;
	cl->count++;
	return 0;
}

/**
 * Remove chunk at index idx;
 */
static int rm_chunk_remove(rm_chunk_list_t * cl, int idx) {
	cl->count--;
#ifdef DEBUG_CHUNK_INSERT
	printf("removing chunk at index %i. %i chunk(s) moved back.\n",idx,cl->count-idx);
#endif
	memmove(&cl->chunk[idx],&cl->chunk[idx+1],sizeof(*cl->chunk)*(cl->count-idx));
	if(cl->allocated==cl->count+RM_ALLOC_STEP && cl->count!=0) {
		rm_chunk_t * ptr;
		ptr = MYREALLOC(cl->chunk,
			      sizeof(*cl->chunk)*(cl->allocated - RM_ALLOC_STEP));
		if(ptr==NULL) return RM_ENOMEM;
		cl->chunk = ptr;
		cl->allocated -= RM_ALLOC_STEP;
	}
	return 0;
}

/* Frees an allocated chunk. The chunk must be used in the current rl */
int rm_chunk_free(rm_chunk_list_t * rl, size_t start, size_t width)
{
	int op;
	int i;
	/* 
	   cases:
	   - a new free chunk is created.          ( +1 )
	   - an existing free chunk gets bigger.   ( +0 )
	   - 2 free chunks are merged.             ( -1 )
	*/
#ifdef DEBUG_CHUNK_USE
	printf("CHUNK_LIST %p : freeing mem at offset %i, width %i.\n",rl,start,width);
#endif
	op=0;

	for(i=0;i<rl->count;i++) {
		if(CHK_BEFORE(rl,i,start)) break;
	}

	if(i<rl->count) { /* there is a free chunk after this one*/
#ifdef DEBUG_CHUNK_USE
	printf(" - before chunk %i : start = %i, width = %i\n",i,CHK_START(rl,i),CHK_WIDTH(rl,i));
#endif

		/* the chunk must finish before the next free chunk */
		if(!CHK_BEFORE(rl,i,start+width)) {
#ifdef DEBUG_CHUNK_USE
			printf(" * the chunk must finish before the next free chunk (%i / %i)\n",start+width,CHK_END(rl,i));
#endif

			return -1;
		}
		
		/* we can extend the next chunk */
		if(CHK_START(rl,i)==start+width) op+=2;
		
	} else { /* there is no free chunk after this one */
		
		if(start+width>rl->size) {

#ifdef DEBUG_CHUNK_USE
			printf(" * the chunk is to big : %i / %i\n",start+width,rl->size);
#endif

			return -1;
		}
	}
	
	if(i>0) { /* there is a chunk before */
		if(CHK_END(rl,i)+1==start) { /* we just extend the previous chunk */
			op+=1;
		}
	}
	
	switch(op) {
	case 0:
		rm_chunk_insert(rl,i,start,width);
		break;
	case 1:
		CHK_WIDTH(rl,i-1)+=width;
		break;
	case 2:
		CHK_WIDTH(rl,i)+=width;
		CHK_START(rl,i)=start;
		break;
	case 3:
		CHK_WIDTH(rl,i-1)+=width+CHK_WIDTH(rl,i);
		rm_chunk_remove(rl,i);
		break;
	}
	return 0;
}

/* Removes a chunk from rl. The chunk must be free in the current rl */
int rm_chunk_use(rm_chunk_list_t * rl, size_t start, size_t width)
{
	size_t s1,s2,w1,w2;
	int i;
	/* 
	   cases:
	   - a free chunk is split in two.        ( +1 )
	   - an existing free chunk gets smaller. ( +0 )
	   - an existing free chunk disapears     ( -1 )

	 */
	
	
#ifdef DEBUG_CHUNK_USE
	printf("CHUNK_LIST %p : using mem at offset %i, width %i (end at %i).\n",rl,start,width,start+width-1);
#endif
	/* find the first index concerned. */
	for(i=0;i<rl->count;i++) {
		if(CHK_IN(rl,i,start)) break;
	}
	
	if(i==rl->count) {
#ifdef DEBUG_CHUNK_USE
		printf(" * there should be a free chunk containing start\n");
#endif
		return -1;
	}

#ifdef DEBUG_CHUNK_USE
	printf(" - using chunk %i : start = %i, width = %i\n",i,CHK_START(rl,i),CHK_WIDTH(rl,i));
#endif

	if(! CHK_IN(rl,i,start+width-1)) {
#ifdef DEBUG_CHUNK_USE
		printf(" * the chunk should also contain the end (%i / %i)\n",start+width-1,CHK_END(rl,i));
#endif	
		return -1;
	}
	
	if(CHK_WIDTH(rl,i)==width) {
		/* case 3 : the chunk is simply removed */
		rm_chunk_remove(rl,i);
		return 0;
	}
	
	if(CHK_START(rl,i)==start) {
		CHK_WIDTH(rl,i)-=width;
		CHK_START(rl,i)+=width;
		return 0;
	}

	if(CHK_END(rl,i)==start+width-1) {
		CHK_WIDTH(rl,i)-=width;
		return 0;
	}

	/* we have to split the chunk in two chunks. */

	s1=CHK_START(rl,i);
	w1=start-s1;
	
	s2=start+width;
	w2=CHK_END(rl,i)-s2+1;

	CHK_WIDTH(rl,i)=w2;
	CHK_START(rl,i)=s2;
	return rm_chunk_insert(rl,i,s1,w1);
}

void rm_chunk_print(rm_chunk_list_t * cl) {
	size_t remaining;
	int i;
	remaining=0;
	printf("RM_CHUNK %p\n",cl);
	printf("chunks : %i / %i\n",cl->count, cl->allocated);
	printf("--------------------------------------\n");
	for(i=0;i<cl->count;i++) {
		printf("[ %i - %i (%i) ]\n",CHK_START(cl,i),CHK_END(cl,i),CHK_WIDTH(cl,i));
		remaining+=CHK_WIDTH(cl,i);
	}
	printf("--------------------------------------\n");
	printf("Free memory : %i / %i\n",remaining,cl->size);
}

int rm_chunk_allocate_range(rm_chunk_list_t * cl, rm_range_t * r, size_t relpad) {
	size_t i;
	size_t offset;
	if(r->attribute.stride==r->attribute.width) { /* padding is null */
		return rm_chunk_use(cl,r->attribute.start,r->attribute.width*r->attribute.height);
	}
	/* non zero padding */
	if(r->attribute.stride-r->attribute.width>relpad) {
		/* if the padding is not relevant, allocate as a whole */
		return rm_chunk_use(cl,r->attribute.start,(r->attribute.stride*r->attribute.height)-(r->attribute.stride-r->attribute.width));
	}
	/* else allocates normaly */
	offset=r->attribute.start;
	for(i=0;i<r->attribute.height;i++) {
		offset+=r->attribute.stride;
		if(rm_chunk_use(cl,offset,r->attribute.width)<0)
			return -1;
	}
	return 0;
}

int rm_chunk_free_range(rm_chunk_list_t * cl, rm_range_t * r, size_t relpad) {
	size_t i;
	size_t offset;
	if(r->attribute.stride==r->attribute.width) {
		return rm_chunk_free(cl,r->attribute.start,r->attribute.width*r->attribute.height);
	}
	/* non zero padding */
	if(r->attribute.stride-r->attribute.width>relpad) {
		/* if the padding is not relevant, frees as a whole */
		return rm_chunk_free(cl,r->attribute.start,(r->attribute.stride*r->attribute.height)-(r->attribute.stride-r->attribute.width));
	}
	/* else frees normaly */
	offset=r->attribute.start;
	for(i=0;i<r->attribute.height;i++) {
		if(rm_chunk_free(cl,offset,r->attribute.width)<0)
			return -1;
	}
	return 0;
}

/*****************************************************************************
 * Range Manager
 */
void rm_range_print(rm_range_list_t * r,int i) {
	printf("---------------------------\n");
	printf("- dimensions  : %ix%i\n",RM_WIDTH(r,i),RM_HEIGHT(r,i));
	if(RM_CHECK_FLAGS(r,i,RANGE_RELOCATABLE)) {
		printf("- relocatable\n");
	} else {
		printf("- not relocatable\n");
	}
	printf("- constraints :");
	if(RM_CHECK_FLAGS(r,i,RANGE_START_MIN)) {
		printf(" start_min=%i",RM_CSTR_START_MIN(r,i));
	}
	if(RM_CHECK_FLAGS(r,i,RANGE_START_MAX)) {
		printf(" start_max=%i",RM_CSTR_START_MAX(r,i));
	}
	if(RM_CHECK_FLAGS(r,i,RANGE_START_ALIGN)) {
		printf(" start_align=%i",RM_CSTR_START_ALIGN(r,i));
	}
	if(RM_CHECK_FLAGS(r,i,RANGE_STRIDE_ALIGN)) {
		printf(" stride_align=%i",RM_CSTR_STRIDE_ALIGN(r,i));
	}
	printf("\n");
	if(RM_CHECK_FLAGS(r,i,RANGE_OK)) {
		printf("- located at offset %i with stride %i, end at %i.\n",RM_START(r,i),RM_STRIDE(r,i),RM_END(r,i));
	} else {
		printf("- not allocated\n");
	}
	printf ("\n");
}

int rm_list_init(rm_range_list_t ** rl) {
	
	*rl = calloc(1, sizeof(**rl));
	
	if (*rl == NULL) return RM_ENOMEM;
	
	(*rl)->range = 
		calloc(RM_ALLOC_STEP, sizeof(*((*rl)->range)));
	
	if ((*rl)->range == NULL) { 
		free(*rl);
		*rl = NULL;
		return RM_ENOMEM;
	}
	
	(*rl)->allocated = RM_ALLOC_STEP;
	(*rl)->count=0;
	return RM_OK;
}


int rm_list_exit(rm_range_list_t ** rl)
{
        free((*rl)->range);
	free(*rl);
	*rl = NULL;
	
	return RM_OK;
}

int rm_list_remove(rm_range_list_t * rl, int idx)
{
	if(idx>=rl->count) return RM_EINDEX;
	memmove(&rl->range[idx+1],&rl->range[idx],(idx+1-rl->count)*sizeof(*rl->range));
	if((--rl->count)+RM_ALLOC_STEP > rl->allocated) {
		rm_range_t * ptr;
		ptr = MYREALLOC(rl->range,
			      sizeof(*rl->range)*(rl->allocated - RM_ALLOC_STEP));
		if (ptr != NULL) {
			rl->range = ptr;
			rl->allocated -= RM_ALLOC_STEP;
		}
	}
	return RM_OK;
}

/* add range to a range list */
int rm_list_add(rm_range_list_t * rl, rm_range_t * rm) {
	if(rl->count==rl->allocated) {
		rm_range_t * ptr;
		ptr=MYREALLOC(rl->range,
			     sizeof(*rl->range)*(rl->allocated + RM_ALLOC_STEP));
		if (ptr != NULL) {
			rl->range = ptr;
			rl->allocated += RM_ALLOC_STEP;
		} else {
			return RM_ENOMEM;
		}
	}
	rl->range[rl->count]=*rm;
	return rl->count++; /* return the index */
}

void rm_list_print(rm_range_list_t * rl, size_t size) {
	size_t remaining;
	int i;
	remaining=size;
	printf("Memory chunk %p\n",rl);
	printf("Ranges : %i / %i\n",rl->count, rl->allocated);
	printf("--------------------------------------\n");
	for(i=0;i<rl->count;i++) {
		remaining-=RM_WIDTH(rl,i)*RM_HEIGHT(rl,i);
		rm_range_print(rl,i);
	}
	printf("Free memory : %i / %i\n",remaining,size);
}

int rm_list_fit(rm_range_list_t * rl, rm_range_list_t * req, size_t max) {
	
	int i,j;
	size_t tmp,mwidth,mpad;
	size_t tstart;
	rm_chunk_list_t * cl;

	/*
	   At first get rid of the ones that will not fit anyway.
	*/

	for(i=0;i<req->count;i++) {
		/* printf("testing range %i...\n",i); */
		rm_range_print(req,i);
		/* test if it's not to big */
		tmp=0;
		mpad=0;
		mwidth=RM_WIDTH(req,i);
		if(RM_CHECK_FLAGS(req,i,RANGE_START_MIN)) 
			tmp=RM_CSTR_START_MIN(req,i);
		if(RM_CHECK_FLAGS(req,i,RANGE_STRIDE_ALIGN)) {
			mpad=RM_CSTR_STRIDE_ALIGN(req,i)-(mwidth%RM_CSTR_STRIDE_ALIGN(req,i));
			mwidth+=mpad;
		}
		if(RM_HEIGHT(req,i)*mwidth-mpad+tmp > max) {
			/* it can't fit in the given memory */
			printf("range %i can't fit in the given memory : %i / %i\n",i,RM_HEIGHT(req,i)*mwidth-mpad+tmp,max);
			RM_SET_FLAGS(req,i,RANGE_NO_FIT);
			continue;
		}

		/* check for conflict with an existing non relocatable range */
		/* This can be skipped for now, until rm_range_compatible is implemented.
		
		for(j=0;j<rl->count;j++) {
			if(RM_CHECK_FLAGS(rl,j,RANGE_RELOCATABLE)) {
				if(rm_range_compatible(cl,j,req,j)==0) {
					RM_SET_FLAGS(res,i,FLAG_NOFIT);
					continue;
				}
			}
		}
		   
		*/
	}
	
	/*
	  
	  First strategy :
	  
	  tries to pack ranges in the right most hole
	  
	*/
	
	/* first, compute the free chunks */
	rm_chunk_init(&cl,max);
	for(j=0;j<rl->count;j++) {
		/* TODO : replace 0 with a better value */
		rm_chunk_allocate_range(cl,&rl->range[j],0);
	}
	
	/* starting from first range in the request list,
	 try to pack it as much as possible to the right. */
	for(i=0;i<req->count;i++) {
		
		if(RM_CHECK_FLAGS(req,i,RANGE_NO_FIT)) continue;
		printf("-------------------------------------------\n");
		printf("trying to fit range %i...\n",i);
		/*
		  set the minimum possible stride.
		 */
		if(RM_CHECK_FLAGS(req,i,RANGE_STRIDE_ALIGN)) {
			RM_STRIDE(req,i)=RM_WIDTH(req,i)+RM_CSTR_STRIDE_ALIGN(req,i);
		} else {
			RM_STRIDE(req,i)=RM_WIDTH(req,i);
		}
		printf(" - stride set to %i...\n",RM_STRIDE(req,i));
		/*
		  starting at the right most free chunk,
		   find if the range fits
		*/
		mwidth=RM_STRIDE(req,i)*RM_HEIGHT(req,i)-RM_PADDING(req,i); /* the minimum width */
		for(j=cl->count-1;j>=0;j--) {
			printf(" trying hole %i...\n",j);
			if(mwidth>CHK_WIDTH(cl,j)) { printf("  too big.\n"); continue; };
			tstart=CHK_END(cl,j)-mwidth+1;
			/* the minimum start */
			if(RM_CHECK_FLAGS(req,i,RANGE_START_ALIGN)) {
				/* moves back on the alignement */
				tstart-=tstart%RM_CSTR_START_ALIGN(req,i);
				/* check if we still start within the range */
				if(CHK_BEFORE(cl,j,tstart)) { printf("  can't start within range.\n "); continue; };
			}
			
			/* check if we're before min */
			if(RM_CHECK_FLAGS(req,i,RANGE_START_MIN)) {
				if (tstart<RM_CSTR_START_MIN(req,i)) { printf("  start < min\n"); continue; };
			}
			
			/* check if we need to move back to start_max */
			if(RM_CHECK_FLAGS(req,i,RANGE_START_MAX)) {
				if (tstart>RM_CSTR_START_MAX(req,i)) {
					tstart=RM_CSTR_START_MAX(req,i);
					if (CHK_BEFORE(cl,j,tstart)) { printf("  start > max"); continue; };
				}
			}
			
			/* we found a good start t*/
			RM_START(req,i)=tstart;
			printf(" - start : %i\n",tstart);
                        /* mark as allocated */
			/* TODO: replace 0 with a better value */
			if(rm_chunk_allocate_range(cl,&req->range[i],0)<0) {
				printf("Error allocating chunk...\n");
			} else {
				RM_SET_FLAGS(req,i,RANGE_OK);
			}
			break; /* for(j==cl-... */
		}
	}
	
	/*
	  clean up;
	*/
	rm_chunk_exit(&cl);
	
	/*
	  This solution is definitely not good. We must be better heuristic and juggle
	  allocated ranges around. The req list and free chunk could be sorted so that the
	  most constrained ranges get allocated first, and the smallest ranges get allocated
	  in the smallest chunks.
	 */
	printf("done with allocation..\n");
	return 0;
}


/*****************************************************************************
 * Batchop administrative functions
 */

batchop_t bo_calloc(int numparms, u_int64_t *defblock) {
	batchop_t res;
	int idx;

	res = calloc(1, sizeof(struct batchop));
	if (res == NULL) return NULL;

	res->parms = calloc(numparms, sizeof(struct batchparm));
	if (res->parms == NULL) {
		free(res);
		return NULL;
	}

	res->numparms = numparms;
	for (idx = 0; idx < res->numparms; idx++)
		res->parms[idx].block = defblock;

	return res;
}

void bo_free(batchop_t this) {
	if (this != NULL) {
		if (this->parms != NULL) free(this->parms);
		free (this);
	}
}
