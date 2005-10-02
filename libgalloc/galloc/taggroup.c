/* $Id$
******************************************************************************

   LibGalloc: utility functions for nested taggroups manipulation

   Copyright (C) 2003 Christoph Egger   [Christoph_Egger@t-online.de]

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
#include <ggi/internal/galloc_debug.h>
#include <ggi/internal/galloc_int.h>


/* Tag Group property functions
 */


/* Returns zero, if no taghead */
int ggiGAIsTagHead(ggiGA_resource_taghandle handle)
{
	LIB_ASSERT(handle != NULL, "handle == NULL");

	return ((ggiGA_FULLTYPE(handle)
		== GA_RT_RESLIST_TAGHEAD) ? 1 : 0);
}	/* ggiGAIsTagHead */


int ggiGAInTagGroup(ggiGA_resource_taghandle handle, tag_t tag)
{
	tag_t tmp;

	LIB_ASSERT(handle != NULL, "handle == NULL");

	tmp = ggiGAGetTag(handle);

	return ((tmp == tag) ? 1 : 0);
}	/* ggiGAInTagGroup */



/* Tag Group manipulation functions
 */

int ggiGATagGroupInit(ggiGA_resource_taghandle handle)
{
	LIB_ASSERT(handle != NULL, "handle == NULL");

	/* initialize tag group by making
	 * a 1 member ring list.
	 */
	handle->left = handle->right = handle;

	/* Also initialize second link in Tag Group Heads */
	if (ggiGAIsTagHead(handle)) {
		((ggiGA_taghead_t)handle)->left2 = 
			((ggiGA_taghead_t)handle)->right2 = handle;
	}	/* if */

	return GALLOC_OK;
}	/* ggiGATagGroupInit */


int ggiGATagGroupAdd(ggiGA_resource_taggroup list,
			ggiGA_resource_handle resource)
{
	ggiGA_resource_handle cap = NULL;

	LIB_ASSERT(list != NULL, "list == NULL");
	LIB_ASSERT(resource != NULL, "resource == NULL");

	LIB_ASSERT(ggiGA_TAG(list) > 0, "Tag Id must be positive");
	LIB_ASSERT(ggiGA_TAG(resource) > 0, "Tag Id must be positive");

	/* note, tagheads may also be added into
	 * a ring list.
	 */
	if (ggiGAIsCap(resource)) return GALLOC_OK;

	if (!ggiGAInTagGroup(list, ggiGA_TAG(resource))) {
		return GALLOC_EFAILED;
	}	/* if */

	resource->left = list;
	resource->right = list->right;
	list->right->left = resource;
	list->right = resource;

	/* Caps get pointed to their owners. */
	cap = GG_SIMPLEQ_NEXT(resource, listentry);
	if (cap && ggiGAIsCap(cap)) {
		cap->left = cap->right = resource;
	}	/* if */

	return GALLOC_OK;
}	/* ggiGATagGroupAdd */


int ggiGATagGroupRemove(ggiGA_resource_taggroup list,
			ggiGA_resource_handle resource)
{
	LIB_ASSERT(list != NULL, "list == NULL");
	LIB_ASSERT(remove != NULL, "remove == NULL");

	LIB_ASSERT(ggiGA_TAG(list) > 0, "tag id must be positive");
	LIB_ASSERT(ggiGA_TAG(resource) > 0, "tag id must be positive");
	LIB_ASSERT(!ggiGAIsTagHead(list), "list must have a tag head");

	if (ggiGAIsCap(resource)) return GALLOC_OK;

	list->right = resource->right;
	list->right->left = resource->left;
	resource->left = resource->right = resource;

	return GALLOC_OK;
}	/* ggiGATagGroupRemove */


/* Use this to add Tagheads
 */
int ggiGAAddTagHead(ggiGA_resource_taggroup list,
			ggiGA_resource_taghandle taghead)
{
	int variant_list;
	int variant_taghead;
	ggiGA_taghead_t th;

	variant_list = ggiGAIsMotor(list) ?
			1 : (ggiGAIsCarb(list) ? 2 : 0);
	variant_taghead = ggiGAIsMotor(taghead) ?
			1 : (ggiGAIsCarb(taghead) ? 2 : 0);

	LIB_ASSERT(ggiGAIsTagHead(taghead), "resource must be a tag head");
	if (variant_list != variant_taghead) return GALLOC_EFAILED;

	th = (ggiGA_taghead_t)taghead;
	if (!ggiGAInTagGroup(list, th->tag2)) return GALLOC_EFAILED;

	th->left2 = list;
	th->right2 = list->right;
	list->right->left = taghead;
	list->right = taghead;

	return GALLOC_OK;
}	/* ggiGAAddTagHead */


/* Use this to remove Tagheads
 */
int ggiGARemoveTagHead(ggiGA_resource_taggroup list,
			ggiGA_resource_taghandle taghead)
{
	ggiGA_taghead_t th;

	LIB_ASSERT(ggiGAIsTagHead(taghead), "resource must be a tag head");

	th = (ggiGA_taghead_t)taghead;

	list->right = th->right2;
	list->right->left = th->left2;

	th->left2 = th->right2 = taghead;

	return GALLOC_OK;
}	/* ggiGARemoveTagHead */




/* Tag Group Navigation routines
 */

/* Finds the taghead of res, (but only if it occurs before cthis
 * in the list).  Returns NULL when nothing found.
 */
ggiGA_taghead_t ggiGAFindTagHeadInList(ggiGA_resource_list list,
				ggiGA_resource_handle cthis)
{
	ggiGA_resource_handle tmp2;
	ggiGA_taghead_t taghead;

	if (!ggiGA_TAG(cthis)) return NULL;

	taghead = NULL;

	tmp2 = GG_SIMPLEQ_FIRST(list);
	while (tmp2 != cthis) {
		if (ggiGAIsTagHead(tmp2)) {
			taghead = (ggiGA_taghead_t)tmp2;
			if (ggiGAInTagGroup(cthis, taghead->tag2)) {
				return taghead;
			}	/* if */
		}	/* if */

		tmp2 = GG_SIMPLEQ_NEXT(tmp2, listentry);
	}	/* while */

	return NULL;
}	/* ggiGAFindTagHeadInList */


ggiGA_taghead_t ggiGAFindTagHeadInGroup(ggiGA_resource_taggroup list)
{
	ggiGA_resource_taggroup idx;

	LIB_ASSERT(list != NULL, "list == NULL");

	idx = ggiGAGetRight(list);
	while (idx != list) {
		if (ggiGAIsTagHead(idx)) {
			return (ggiGA_taghead_t)idx;
		}

		idx = ggiGAGetRight(idx);
	}	/* while */

	return NULL;
}	/* ggiGAFindTagHeadInGroup */


int ggiGAHasNestedTagGroup(ggiGA_resource_taggroup list)
{
	ggiGA_taghead_t taghead;

	taghead = ggiGAFindTagHeadInGroup(list);
	if (taghead == NULL) {
		/* This taggroup has no taghead at all */
		return -1;
	}	/* if */

	if (ggiGAInTagGroup(list, taghead->tag2)) {
		/* the taghead is in our own taggroup
		 * => we have a nested taggroup
		 */
		return 1;
	}	/* if */

	/* The taghead does NOT belong to our taggroup
	 * => We are the nested taggroup!! :)
	 */
	return 0;
}	/* ggiGAHasNestedTagGroup */
