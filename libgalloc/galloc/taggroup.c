/*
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

#include <ggi/internal/galloc.h>
#include <ggi/internal/galloc_debug.h>


/* Tag Group property functions
 */


/* Returns zero, if no taghead */
int ggiGATagGroupIsHead(ggiGA_resource_handle handle)
{
	LIB_ASSERT(handle != NULL);

	return ((ggiGA_FULLTYPE(handle)
		== GA_RT_RESLIST_TAGHEAD) ? 1 : 0);
}	/* ggiGATagGroupIsHead */


int ggiGABelongs2TagGroup(ggiGA_resource_handle handle, int tag)
{
	int tmp;

	LIB_ASSERT(handle != NULL);

	tmp = ggiGAGetTag(handle);

	return ((tmp == tag) ? 1 : 0);
}	/* ggiGABelongs2TagGroup */



/* Tag Group manipulation functions
 */

int ggiGATagGroupInit(ggiGA_resource_handle handle)
{
	LIB_ASSERT(handle != NULL);

	/* initialize tag group by making
	 * a 1 member ring list.
	 */
	handle->left = handle->right = handle;

	/* Also initialize second link in Tag Group Heads */
	if (ggiGATagGroupIsHead(handle)) {
		((ggiGA_taghead_t)handle)->left2 = 
			((ggiGA_taghead_t)handle)->right2 = handle;
	}	/* if */

	return GALLOC_OK;
}	/* ggiGATagGroupInit */


int ggiGATagGroupAdd(ggiGA_resource_list list,
			ggiGA_resource_handle resource)
{
	ggiGA_resource_handle cap = NULL;

	LIB_ASSERT(list != NULL);
	LIB_ASSERT(resource != NULL);

	LIB_ASSERT(ggiGA_TAG(list) > 0);
	LIB_ASSERT(ggiGA_TAG(resource) > 0);

	/* note, tagheads may also be added into
	 * a ring list.
	 */
	if (ggiGAIsCap(resource)) return GALLOC_OK;

	if (!ggiGABelongs2TagGroup(list, ggiGA_TAG(resource))) {
		return GALLOC_EFAILED;
	}	/* if */

	resource->left = list;
	resource->right = list->right;
	list->right->left = resource;
	list->right = resource;

	/* Caps get pointed to their owners. */
	cap = resource->next;
	if (cap && ggiGAIsCap(cap)) {
		cap->left = cap->right = resource;
	}	/* if */

	return GALLOC_OK;
}	/* ggiGATagGroupAdd */


int ggiGATagGroupRemove(ggiGA_resource_list list,
			ggiGA_resource_handle resource)
{
	LIB_ASSERT(list != NULL);
	LIB_ASSERT(remove != NULL);

	LIB_ASSERT(ggiGA_TAG(list) > 0);
	LIB_ASSERT(ggiGA_TAG(resource) > 0);
	LIB_ASSERT(!ggiGATagGroupIsHead(list));

	if (ggiGAIsCap(resource)) return GALLOC_OK;

	list->right = resource->right;
	list->right->left = resource->left;
	resource->left = resource->right = resource;

	return GALLOC_OK;
}	/* ggiGATagGroupRemove */


/* Use this to add Tagheads
 */
int ggiGATagGroupAddTagHead(ggiGA_resource_list list,
			ggiGA_resource_handle taghead)
{
	int variant_list;
	int variant_taghead;
	ggiGA_taghead_t th;

	variant_list = ggiGAIsMotor(list) ?
			1 : (ggiGAIsCarb(list) ? 2 : 0);
	variant_taghead = ggiGAIsMotor(taghead) ?
			1 : (ggiGAIsCarb(taghead) ? 2 : 0);

	LIB_ASSERT(ggiGATagGroupIsHead(taghead));
	if (variant_list != variant_taghead) return GALLOC_EFAILED;

	th = (ggiGA_taghead_t)taghead;
	if (!ggiGABelongs2TagGroup(list, th->tag2)) return GALLOC_EFAILED;

	th->left2 = list;
	th->right2 = list->right;
	list->right->left = taghead;
	list->right = taghead;

	return GALLOC_OK;
}	/* ggiGATagGroupAddTagHead */


/* Use this to remove Tagheads
 */
int ggiGATagGroupRemoveTagHead(ggiGA_resource_list list,
			ggiGA_resource_handle taghead)
{
	ggiGA_taghead_t th;

	LIB_ASSERT(ggiGATagGroupIsHead(taghead));

	th = (ggiGA_taghead_t)taghead;

	list->right = th->right2;
	list->right->left = th->left2;

	th->left2 = th->right2 = taghead;

	return GALLOC_OK;
}	/* ggiGATagGroupRemoveTagHead */


/* Used to create Motors only ring lists
 */
int ggiGATagGroupAddMotor(ggiGA_resource_handle handle,
			ggiGA_resource_handle motor)
{
	LIB_ASSERT(ggiGAIsMotor(motor));
	if (!ggiGAIsMotor(motor)) return GALLOC_EFAILED;

	if (!ggiGABelongs2TagGroup(handle, ggiGA_TAG(motor))) {
		return GALLOC_EFAILED;
	}	/* if */

	return ggiGATagGroupAdd(handle, motor);
}	/* ggiGATagGroupAddMotor */


int ggiGATagGroupAddCarb(ggiGA_resource_handle handle,
			ggiGA_resource_handle carb)
{
	LIB_ASSERT(ggiGAIsCarb(carb));
	if (!ggiGAIsMotor(carb)) return GALLOC_EFAILED;

	if (!ggiGABelongs2TagGroup(handle, ggiGA_TAG(carb))) {
		return GALLOC_EFAILED;
	}	/* if */

	return ggiGATagGroupAdd(handle, carb);
}	/* ggiGATagGroupAddCarb */


int ggiGATagGroupAddTank(ggiGA_resource_handle handle,
			ggiGA_resource_handle tank)
{
	LIB_ASSERT(ggiGAIsTank(tank));
	if (!ggiGAIsMotor(tank)) return GALLOC_EFAILED;

	if (!ggiGABelongs2TagGroup(handle, ggiGA_TAG(tank))) {
		return GALLOC_EFAILED;
	}	/* if */

	return ggiGATagGroupAdd(handle, tank);
}	/* ggiGATagGroupAddTank */




/* Tag Group Navigation routines
 */

ggiGA_resource_handle ggiGATagGroupGetLeft(ggiGA_resource_handle handle)
{
	LIB_ASSERT(handle != NULL);

	/* A ring list has NEVER an empty member */
	LIB_ASSERT(handle->left != NULL);

	return handle->left;
}	/* ggiGATagGroupGetLeft */


ggiGA_resource_handle ggiGATagGroupGetRight(ggiGA_resource_handle handle)
{
	LIB_ASSERT(handle != NULL);

	/* A ring list has NEVER an empty member */
	LIB_ASSERT(handle->right != NULL);

	return handle->right;
}	/* ggiGATagGroupGetRight */


ggiGA_resource_handle ggiGATagGroupHeadGetLeft(ggiGA_resource_handle handle)
{
	ggiGA_taghead_t th;

	LIB_ASSERT(handle != NULL);

	if (!ggiGATagGroupIsHead(handle)) return NULL;
	th = (ggiGA_taghead_t)handle;

	/* A ring list has NEVER an empty member */
	LIB_ASSERT(th->left2 != NULL);

	return th->left2;
}	/* ggiGATagGroupHeadGetLeft */


ggiGA_resource_handle ggiGATagGroupHeadGetRight(ggiGA_resource_handle handle)
{
	ggiGA_taghead_t th;

	LIB_ASSERT(handle != NULL);

	if (!ggiGATagGroupIsHead(handle)) return NULL;
	th = (ggiGA_taghead_t)handle;

	/* A ring list has NEVER an empty member */
	LIB_ASSERT(th->right2 != NULL);

	return th->right2;
}	/* ggiGATagGroupHeadGetRight */


/* Finds the taghead of res, (but only if it occurs before cthis
 * in the list).  Returns NULL when nothing found.
 */
ggiGA_taghead_t ggiGATagGroupFindTagHead(ggiGA_resource_list list,
					ggiGA_resource_handle cthis)
{
	ggiGA_resource_handle tmp2;
	ggiGA_taghead_t taghead;

	if (!ggiGA_TAG(cthis)) return NULL;

	tmp2 = list;
	taghead = NULL;

	while (tmp2 != cthis) {
		if (!ggiGATagGroupIsHead(tmp2))
		  goto skip;
		taghead = (ggiGA_taghead_t)tmp2;
		if (ggiGA_TAG(cthis) == taghead->tag2) break;
		taghead = NULL;
	skip:
		tmp2 = tmp2->next;
	}	/* while */
	return taghead;
}	/* ggiGATagGroupFindTagHead */
