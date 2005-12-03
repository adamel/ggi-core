/* $Id$
******************************************************************************

   LibGalloc: utility functions for taghead manipulation

   Copyright (C) 2005 Christoph Egger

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

#include "config.h"
#include <ggi/internal/galloc.h>
#include <ggi/internal/galloc_int.h>
#include <ggi/internal/galloc_debug.h>

#include <string.h>


#define ggiGATagHeadGetSize(size)	\
	do {									\
		size = sizeof(struct ggiGA_taghead);				\
		if (sizeof(struct ggiGA_resource) > sizeof(struct ggiGA_taghead)) {	\
			size = sizeof(struct ggiGA_resource);			\
		}								\
	} while(0)


ggiGA_taghead_t ggiGACreateTagHead(void)
{
	size_t size;
	ggiGA_taghead_t taghead;

	ggiGATagHeadGetSize(size);

	taghead = calloc(1, size);
	return taghead;
}


int ggiGADestroyTagHead(ggiGA_taghead_t taghead)
{
	free(taghead);
	return 0;
}


ggiGA_taghead_t ggiGATagHeadClone(ggiGA_taghead_t taghead)
{
	size_t size;
	ggiGA_taghead_t th;

	th = ggiGACreateTagHead();
	if (th == NULL) return NULL;

	ggiGATagHeadGetSize(size);
	memcpy(th, taghead, size);

	th->left = NULL;
	th->right = NULL;

	th->left2 = NULL;
	th->right2 = NULL;
	return th;
}
