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

#ifndef _GGI_MMUTIL_H
#define _GGI_MMUTIL_H


#include <sys/types.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>


/*******************************************
 *        RANGE MANAGER
 */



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


/*******************************************
 *        BATCH OPERATION
 */




/***************** Generic endian/bitorder swapping macros *******************
 * This being several millenia AFTER mankind invented the wheel,
 * one would THINK there would be a standard (or at least popular) 
 * header for this type of thing, but damned if I can find one... 
 */


#define BO_SWAB64_32(v) ((v<<32) | (v>>32))
#define BO_SWAB64_16(v) \
(((v<<16) & 0xffff0000ffff0000) | ((v>>16) & 0x0000ffff0000ffff))

#define BO_SWAB64_8(v)  \
(((v<<8)  & 0xff00ff00ff00ff00) | ((v>>8)  & 0x00ff00ff00ff00ff))
#define BO_SWAB64_4(v)  \
(((v<<4)  & 0xf0f0f0f0f0f0f0f0) | ((v>>4)  & 0x0f0f0f0f0f0f0f0f))
#define BO_SWAB64_2(v)  \
(((v<<2)  & 0xcccccccccccccccc) | ((v>>2)  & 0x3333333333333333))
#define BO_SWAB64_1(v)  \
(((v<<1)  & 0xaaaaaaaaaaaaaaaa) | ((v>>1)  & 0x5555555555555555))
#define BO_RE64(v) BO_SWAB64_8(BO_SWAB64_16(BO_SWAB64_32(v)))
#define BO_BACKASS64(v) BO_SWAB64_1(BO_SWAB64_2(BO_SWAB64_4(BO_RE64(v))))

#define BO_SWAB32_16(v) ((v<<16) | (v>>16))
#define BO_SWAB32_8(v) (((v<<8) & 0xff00ff00) | ((v>>8) & 0x00ff00ff))
#define BO_SWAB32_4(v) (((v<<4) & 0xf0f0f0f0) | ((v>>4) & 0x0f0f0f0f))
#define BO_SWAB32_2(v) (((v<<2) & 0xcccccccc) | ((v>>2) & 0x33333333))
#define BO_SWAB32_1(v) (((v<<1) & 0xaaaaaaaa) | ((v>>1) & 0x55555555))
#define BO_RE32(v) BO_SWAB32_8(BO_SWAB32_16(v))
#define BO_BACKASS32(v) BO_SWAB32_1(BO_SWAB32_2(BO_SWAB32_4(BO_RE32_8(v))))

#define BO_SWAB16_8(v) ((v<<8) | (v>>8))
#define BO_SWAB16_4(v) (((v<<4) & 0xf0f0) | ((v>>4) & 0x0f0f))
#define BO_SWAB16_2(v) (((v<<2) & 0xcccc) | ((v>>2) & 0x3333))
#define BO_SWAB16_1(v) (((v<<1) & 0xaaaa) | ((v>>1) & 0x5555))
#define BO_RE16(v) BO_SWAB16_8(v)
#define BO_BACKASS16(v) BO_SWAB16_1(BO_SWAB16_2(BO_SWAB16_4(BO_SWAB16_8(v))))

#define BO_SWAB8_4(v) ((v<<4) | (v>>4))
#define BO_SWAB8_2(v) (((v<<2) & 0xcc) | ((v>>2) & 0x33))
#define BO_SWAB8_1(v) (((v<<1) & 0xaa) | ((v>>1) & 0x55))
#define BO_BACKASS8(v) BO_SWAB8_1(BO_SWAB8_2(BO_SWAB8_4(v)))

/* These defines apply to the parmtype members in struct batchparm.
 */

#define BO_PT_TYPE_MASK		0x0000ff00
#define BO_PT_SUBTYPE_MASK	0x0000ffff
#define BO_PT_SINT              0x40000000 /* field, arg are signed 2s comp */
#define BO_PT_JUSTIFY_MS	0x20000000 /* Keep most signifigant */
#define BO_PT_INVERT		0x10000000 /* Active low bits */
#define BO_PT_ARG_MASK		0x00f00000 /* Operation with arg member */
#define BO_PT_CMP_EQ		0x00100000
#define BO_PT_CMP_LT		0x00200000
#define BO_PT_CMP_LTE		0x00300000
#define BO_PT_CMP_GT		0x00400000
#define BO_PT_CMP_GTE		0x00500000
#define BO_PT_CMP_NE		0x00600000
#define BO_PT_ADD               0x00800000
#define BO_PT_NEGATE            0x50800000 /* arg must contain +1 for this */


/* The following flags refer to the endian member of the batchparm.
 * BO_EB* pertain to the block in which the feilds are stored
 * BO_EP* pertain to the feild after any block endianness has been removed
 */
#define BO_EB_MASK		0xfc000000 /* Endianness of block */
#define BO_EB_RE_32		0x80000000 /* Swap 32 bit chunks */
#define BO_EB_RE_16		0x40000000 /* Swap 16 bit chunks */
#define BO_EB_RE_8 		0x20000000 /* Swap bytes */
#define BO_EB_RE_4		0x10000000 /* Swap nybbles */
#define BO_EB_RE_2		0x08000000 /* Swap 2 bit chunks */
#define BO_EB_RE_1		0x04000000 /* Swap bits */
#define BO_AW_MASK		0x00f00000 /* Access widths of block */
#define BO_AW_8			0x00800000 /* 64-bit access OK */
#define BO_AW_4			0x00400000 /* 32-bit access OK */
#define BO_AW_2			0x00200000 /* 16-bit access OK */
#define BO_AW_1			0x00100000 /* 8-bit access OK */
#define BO_AW_ANY		0x00000000 /* access unused OK, any width */
#define BO_EP_MASK              0x0000fc00 /* Endianness of field */
#define BO_EP_RE_32		0x00008000 /* Swap 32 bit chunks */
#define BO_EP_RE_16		0x00004000 /* Swap 16 bit chunks */
#define BO_EP_RE_8 		0x00002000 /* Swap bytes */
#define BO_EP_RE_4		0x00001000 /* Swap nybbles */
#define BO_EP_RE_2		0x00000800 /* Swap 2 bit chunks */
#define BO_EP_RE_1		0x00000400 /* Swap bits */
#define BO_EP_BACKASS_WORDS	0x00003c00 /* full Reverse bit order words */
#define BO_EP_BACKASS_BYTES	0x00001c00 /* full Reverse bit order bytes */

/* These operations are used to adjust endianness when 
   reading/writing batchparm data. */

#if __BYTE_ORDER == __LITTLE_ENDIAN

#define BO_DO_BLOCKSWAB64(p, v) \
	do {								\
		if (!(p->access & BO_EB_RE_32)) v = BO_SWAB64_32(v);	\
		if (!(p->access & BO_EB_RE_16)) v = BO_SWAB64_16(v);	\
		if (!(p->access & BO_EB_RE_8))  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB32(p, v) \
	do {								\
		if (!(p->access & BO_EB_RE_16)) v = BO_SWAB64_16(v);	\
		if (!(p->access & BO_EB_RE_8))  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB16(p, v) \
	do {								\
		if (!(p->access & BO_EB_RE_8))  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB8(p, v) \
	do {								\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);


#define BO_DO_PARMSWAB64(p, v) \
	do {								\
		if (!(p->access & BO_EP_RE_32)) v = BO_SWAB64_32(v);	\
		if (!(p->access & BO_EP_RE_16)) v = BO_SWAB64_16(v);	\
		if (!(p->access & BO_EP_RE_8))  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB32(p, v) \
	do {								\
		if (!(p->access & BO_EP_RE_16)) v = BO_SWAB64_16(v);	\
		if (!(p->access & BO_EP_RE_8))  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB16(p, v) \
	do {								\
		if (!(p->access & BO_EP_RE_8))  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB8(p, v) \
	do {								\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_ENDIANNESS_IMPLEMENTED
#endif

#if __BYTE_ORDER == __BIG_ENDIAN
#define BO_DO_BLOCKSWAB64(p, v) \
	do {								\
		if (p->access & BO_EB_RE_32) v = BO_SWAB64_32(v);	\
		if (p->access & BO_EB_RE_16) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EB_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB32(p, v) \
	do {								\
		if (p->access & BO_EB_RE_16) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EB_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB16(p, v) \
	do {								\
		if (p->access & BO_EB_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB8(p, v) \
	do {								\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);


#define BO_DO_PARMSWAB64(p, v) \
	do {								\
		if (p->access & BO_EP_RE_32) v = BO_SWAB64_32(v);	\
		if (p->access & BO_EP_RE_16) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EP_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB32(p, v) \
	do {								\
		if (p->access & BO_EP_RE_16) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EP_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB16(p, v) \
	do {								\
		if (p->access & BO_EP_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB8(p, v) \
	do {								\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);
#define BO_ENDIANNESS_IMPLEMENTED
#endif

#if __BYTE_ORDER == __PDP_ENDIAN
#define BO_DO_BLOCKSWAB64(p, v) \
	do {								\
		if (p->access & BO_EB_RE_32) v = BO_SWAB64_32(v);	\
		if (!(p->access & BO_EB_RE_16)) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EB_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB32(p, v) \
	do {								\
		if (!(p->access & BO_EB_RE_16)) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EB_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB16(p, v) \
	do {								\
		if (p->access & BO_EB_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_BLOCKSWAB8(p, v) \
	do {								\
		if (p->access & BO_EB_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EB_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EB_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);


#define BO_DO_PARMSWAB64(p, v) \
	do {								\
		if (p->access & BO_EP_RE_32) v = BO_SWAB64_32(v);	\
		if (!(p->access & BO_EP_RE_16)) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EP_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB32(p, v) \
	do {								\
		if (!(p->access & BO_EP_RE_16)) v = BO_SWAB64_16(v);	\
		if (p->access & BO_EP_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB16(p, v) \
	do {								\
		if (p->access & BO_EP_RE_8)  v = BO_SWAB64_8(v);	\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);

#define BO_DO_PARMSWAB8(p, v) \
	do {								\
		if (p->access & BO_EP_RE_4)  v = BO_SWAB64_4(v);	\
		if (p->access & BO_EP_RE_2)  v = BO_SWAB64_2(v);	\
		if (p->access & BO_EP_RE_1)  v = BO_SWAB64_1(v);	\
	} while (0);
#define BO_ENDIANNESS_IMPLEMENTED
#endif

#ifndef BO_ENDIANNESS_IMPLEMENTED
#error Code not available for your endianness
#endif


/* The following flags apply to the in.flags/out.flags members */
#define BO_TRANSIENT_IS	    0x80000000 /* This parm is a transient. */
#define BO_TRANSIENT_LOADED 0x40000000 /* transient initial val loaded */
#define BO_TRANSIENT_LINKED 0x20000000 /* parm loads to/from a transient */

/**************** batchparm and batchop structures ***************************/

struct batchparm {
        u_int64_t *block;       /* 64bit aligned address of block data */
        int offset;             /* Offset in block in bits of first value */
#define BO_BP_OFFSET_MAX 32767
#define BO_BP_OFFSET_MIN -32768
        int step;               /* Stride in bits to next value */
#define BO_BP_STEP_MAX   32767
#define BO_BP_STEP_MIN   -32768
        int datasize;           /* Data item size */
#define BO_BP_DATASIZE_MAX 64
        int parmtype;           /* Data item purpose and adjuster flags. */
        int access;             /* Describes endianness of block/parm field */
        int transient;          /* Flags for handling transients */
	union {			/* Argument to adjuster */
	  u_int64_t	u64;
	  int64_t	s64;
	} arg;
	struct { /* in, out pointers value in to current batchop "row" */
		union {		/*  pointer to current value */
			u_int64_t *u64; /* 64bit-aligned */
			u_int32_t *u32; /* 32bit-aligned */
			u_int16_t *u16; /* 16bit-aligned */
			u_int8_t  *u8;  /* 8bit-aligned  */
			int64_t   *s64; /* 64bit-aligned signed */
			int32_t   *s32; /* 32bit-aligned signed */
			int16_t   *s16; /* 16bit-aligned signed */
			int8_t    *s8;  /* 8bit-aligned  signed */
		} ptr;
                int boff; 		/* Bit offset from ptr */
		int flags;		/* Other transfer state */
        } in, out;
        struct { /* match structure used to tie batchops together */
                int src;	/* Which source parm other batchop to use */
                int parmtype;   /* Cached data adjustment */
                int size;       /* Cached size adjustment */
        } match;
};


typedef struct batchop *batchop_t;
typedef void (bo_match_func)(batchop_t src, batchop_t dest);
typedef void (bo_go_func)(batchop_t src, batchop_t dest, int n);

struct batchop {
	struct batchparm *parms;/* Pointer to batchparms contained here. */
	int numparms;		/* Number of batchparms contained here. */

	bo_match_func *match;	/* Function to match to a source batchop */
	struct batchop *lastmatch;   /* Last source batchop we matched to */

	bo_go_func *go;		/* Function to transfer data from lastmatch */
	struct {		/* Current row of transfer from lastmatch */
		int idx;
	} in, out;		
#define BO_IDX_MAX 32767
#define BO_IDX_MIN 0
};


void *bo_calloc(int numparms, u_int64_t *defblock);
int bo_def_match(batchop_t src, batchop_t dest);
int bo_def_go(batchop_t src, batchop_t dest, int num);

/* Use of ternary gives us return code and sanity check. */
#define bo_match(src, dest) \
((dest->match == NULL) ? bo_def_match(src, dest) : dest->match(src, dest))

#define bo_go(src, dest, n) \
((dest->go == NULL)    ? bo_def_go(src, dest, n) : dest->go(src, dest, n))


/* Now for lots of building-block macros... oh, if only inline 
 * was pervasive.  I hate debugging code with macros like this... sigh. 
 */

#define _bo_initparms(bo) \
        do {                                                            \
                int _bo_initparms_lcv;                                  \
                for (_bo_initparms_lcv = 0;				\
		     _bo_initparms_lcv < bo->numparms;			\
		     _bo_initparms_lcv++) {				\
                        bo->parms[_bo_initparms_lcv].match.src = -1;    \
                        bo->parms[_bo_initparms_lcv].transient &=	\
				~BO_TRANSIENT_LINKED;     		\
                }                                                       \
        } while(0);

#define _bo_setparmidx(p, dir, idx) \
        do {                                                            \
		int64_t _bo_setparmidx_tmp;				\
		if (p->step > BO_BP_STEP_MAX)				\
			_bo_setparmidx_tmp = BO_BP_STEP_MAX;		\
		else if (p->step < BO_BP_STEP_MIN)			\
			_bo_setparmidx_tmp = BO_BP_STEP_MIN;		\
		else _bo_setparmidx_tmp = p->step;			\
									\
		if (idx > BO_IDX_MAX)					\
			_bo_setparmidx_tmp *= BO_IDX_MAX;		\
		else if (idx < BO_IDX_MIN)				\
			_bo_setparmidx_tmp *= BO_IDX_MIN;		\
		else _bo_setparmidx_tmp *= idx;				\
									\
		if (p->offset > BO_BP_OFFSET_MAX)			\
			_bo_setparmidx_tmp += BO_BP_OFFSET_MAX;		\
		else if (p->offset < BO_BP_OFFSET_MIN)			\
			_bo_setparmidx_tmp += BO_BP_OFFSET_MIN;		\
		else _bo_setparmidx_tmp += p->offset;			\
									\
		p->dir.ptr.u64 = p->block + _bo_setparmidx_tmp/64;	\
		if (_bo_setparmidx_tmp < 0) p->dir.ptr.u64--;		\
		p->dir.boff = _bo_setparmidx_tmp % 64;			\
        } while(0);

#define _bo_setidx(bo, dir, newidx) \
        do {								\
                int _bo_setidx_lcv;					\
                bo->dir.idx = newidx;					\
		if (bo->dir.idx > BO_IDX_MAX) bo->dir.idx = BO_IDX_MAX;	\
		if (bo->dir.idx < BO_IDX_MIN) bo->dir.idx = BO_IDX_MIN;	\
                for (_bo_setidx_lcv = 0;				\
		     _bo_setidx_lcv < bo->numparms;			\
		     _bo_setidx_lcv++)					\
                  _bo_setparmidx((bo->parms + _bo_setidx_lcv),		\
				 dir, bo->dir.idx);			\
        } while(0);

#define bo_set_out_idx(bo, idx) _bo_setidx(bo, out, idx)
#define bo_set_in_idx(bo, idx)  _bo_setidx(bo, in,  idx)

#define _bo_incparmidx(p, dir) \
        do {                                                            \
		if (p->step > BO_BP_STEP_MAX)				\
			p->dir.boff += BO_BP_STEP_MAX;			\
		else if (p->step < BO_BP_STEP_MIN)			\
			p->dir.boff += BO_BP_STEP_MIN;			\
		else p->dir.boff += p->step;				\
                p->dir.ptr.u64 += p->dir.boff/64;   			\
                if (p->dir.boff < 0) p->dir.ptr.u64--;   		\
                p->dir.boff %= 64;					\
        } while (0);

#define _bo_incidx(bo, dir) \
        do {                                                            \
                int _bo_incidx_lcv;					\
		if (bo->dir.idx < BO_IDX_MAX)				\
                	for (_bo_incidx_lcv = 0;			\
			     _bo_incidx_lcv < bo->numparms;		\
			     _bo_incidx_lcv++)				\
                   _bo_incparmidx((bo->parms + _bo_incidx_lcv), dir);   \
                bo->dir.idx++;                                          \
        } while(0);

#define bo_inc_out_idx(bo) _bo_incidx(bo, out)
#define bo_inc_in_idx(bo)  _bo_incidx(bo, in)

#define _bo_matchparm(s, p) \
do {                                                            	\
        int _bo_matchparm_lcv = 0;					\
        while (_bo_matchparm_lcv < s->numparms) {			\
		batchparm *_bo_matchparm_try;				\
		batchparm *_bo_matchparm_cur;				\
									\
		_bo_matchparm_try = &(s->parms[_bo_matchparm_lcv]);	\
									\
                if ((_bo_matchparm_try->parmtype & BO_PT_TYPE_MASK) != 	\
		     p.parmtype & BO_PT_TYPE_MASK)) continue;		\
                if (p.match.src == -1) {				\
			    p.match.src = _bo_matchparm_lcv;		\
			    continue;					\
                }                                               	\
									\
		_bo_matchparm_cur = &(s->parms[p.match.src]);		\
									\
                if (((_bo_matchparm_try->parmtype & BO_PT_SUBTYPE_MASK)	\
		     != (p.parmtype & BO_PT_SUBTYPE_MASK)) &&		\
                    ((_bo_matchparm_try->parmtype & BO_PT_SUBTYPE_MASK)	\
                     == (bo_matchparm_cur->parmtype & BO_PT_SUBTYPE_MASK\
			))) {						\
			p.match.src = _bo_matchparm_lcv;		\
			continue;					\
                }                                               	\
                if (((_bo_matchparm_try->parmtype & BO_PT_SUBTYPE_MASK)	\
		     == (p.parmtype & BO_PT_SUBTYPE_MASK)) &&		\
                    ((_bo_matchparm_try->parmtype & BO_PT_SUBTYPE_MASK)	\
                     != (bo_matchparm_cur->parmtype & BO_PT_SUBTYPE_MASK\
			))) continue;					\
									\
		if ((_bo_matchparm_try->datasize >			\
		     _bo_matchparm_cur->datasize) &&			\
		    (_bo_matchparm_cur->datasize < p.datasize)) {	\
			p.match.src = _bo_matchparm_lcv;		\
			continue;					\
                }                                               	\
		if ((_bo_matchparm_try->datasize <			\
		     _bo_matchparm_cur->datasize) &&			\
		    (_bo_matchparm_cur->datasize <= p.datasize))	\
			continue;					\
		if ((_bo_matchparm_try->datasize <			\
		     _bo_matchparm_cur->datasize) &&			\
		    (_bo_matchparm_try->datasize < p.datasize))		\
			continue;					\
									\
                 _bo_matchparm_lcv++;					\
        }                                                       	\
} while (0);

#define _bo_def_match(s, d) \
        do {								\
                int _bo_def_match_lcv;					\
                for (_bo_def_match_lcv = 0;				\
		     _bo_def_match_lcv < d->numparms;			\
		     _bo_def_match_lcv++) {				\
                        _bo_matchparm(s, d->parms[_bo_def_match_lcv],	\
			~BO_PT_ARG_MASK);				\
                        _bo_matchparm(s, d->parms[_bo_def_match_lcv],	\
			~BO_PT_ADJ_MASK);				\
                }							\
		d->lastmatch = s;					\
        } while (0);



#endif	/* _GGI_MMUTIL_H */
