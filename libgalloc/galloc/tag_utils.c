/*
******************************************************************************

   LibGalloc: utility functions for tagged groups manipulation

   Copyright (C) 2001 Brian S. Julin	[bri@tull.umassp.edu]
   Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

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


int ggiGAIsCompoundHead(ggiGA_resource_handle handle)
{
	int state;

	if (handle == NULL) return 0;

	state = (handle->res_state & (GA_STATE_SEEABOVE | GA_STATE_CAP));

	if (state == 0) {
		return 1;
	} else {
		return 0;
	}	/* if */
}	/* ggiGAIsCompoundHead */


/* true, if it returns non-zero
 */
int ggiGAIsCAP(ggiGA_resource_handle handle)
{
	int state;

	if (handle == NULL) return 0;

	state = (handle->res_state & GA_STATE_CAP);

	if (state != 0) {
		return 1;
	} else {
		return 0;
	}	/* if */
}	/* ggiGAIsCAP */


/* true, if it returns non-zero
 */
int ggiGAIsSeeabove(ggiGA_resource_handle handle)
{
	int state;

	if (handle == NULL) return 0;

	state = (handle->res_state & GA_STATE_SEEABOVE);

	if (state != 0) {
		return 1;
	} else {
		return 0;
	}	/* if */
}	/* ggiGAIsSeeabove */


/* true, if it returns non-zero
 */
int ggiGACompareTag(ggiGA_resource_handle handle1,
		    ggiGA_resource_handle handle2)
{
	if (handle1 == NULL) return 0;
	if (handle2 == NULL) return 0;

	if (ggiGA_TAG(handle1) != ggiGA_TAG(handle2)) return 0;

	return 1;
}	/* ggiGACompareTag */


/* true, if it returns non-zero
 */
int ggiGAHasAttachedSeeAboves(ggiGA_resource_list list,
			      ggiGA_resource_handle handle)
{
	int rc;

	if (handle == NULL) return 0;
	rc = ggiGAIsPresent(list, handle);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return 0;

	if (handle->next == NULL) return 0;
	if (ggiGAIsCAP(handle->next)) {
		handle = handle->next;
		if (handle->next == NULL) return 0;
	}	/* if */
	if (ggiGAIsSeeabove(handle->next)) return 1;

	return 0;
}	/* ggiGAHasAttachedSeeAboves */


int ggiGAAddMutualCompound(ggiGA_resource_list list,
			   ggiGA_resource_handle *handle) {
	ggiGA_resource_handle current;
	int rc;

	current = handle[0];

	rc = ggiGAIsPresent(list, handle[0]);
	if (rc != GALLOC_OK) return rc;
	if (!ggiGAIsCompoundHead(handle[0])) return GALLOC_EFAILED;

	while (ggiGAHasAttachedSeeAboves(list, current)) {
		rc = ggiGAAddMutual(list, handle);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) return GALLOC_EFAILED; /* limit damage. */
		current = current->next;
	}	/* while */

	return GALLOC_OK;
}	/* ggiGAAddMutualCompound */


/* Find last resource before "handle" in "reslist" with the same 
 * tag as "handle" has.  This function has asserts that flag 
 * suspicious calls from API functions, so if you need it for other
 * purposes, dup it.
 */
ggiGA_resource_handle ggiGAFindPrevTag(ggiGA_resource_list reslist,
				       ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle result = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(ggiGAIsPresent(reslist, handle));

	current = reslist;
	while (current != NULL) {

		if (current == handle) goto finish;

		if (ggiGACompareTag(current, handle)) {
			result = current;

			/* In order to have gotten this far, 
			 * previous should have succeeded.
			 */
			LIB_ASSERT(!ggiGAIsFailed(result));
		}	/* if */
		current = current->next;
	}	/* while */

 finish:
	return(result);

}	/* ggiGAFindPrevTag */


ggiGA_resource_handle ggiGAFindNextTag(ggiGA_resource_list reslist,
				       ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;

	LIB_ASSERT(ggiGAIsPresent(reslist, handle) == GALLOC_OK);

	current = reslist;
	while (current != NULL) {
		if (current == handle) break;
		current = current->next;
	}	/* while */

	LIB_ASSERT(current != NULL);
	if (current == NULL) return NULL;

	while (current != NULL) {
		current = current->next;

		if (ggiGACompareTag(current, handle)) {
			LIB_ASSERT(!ggiGAIsFailed(current));
			break;
		}	/* if */
	}	/* while */

	/* if there are no more tagged resources, then
	 * current == NULL here
	 */

	return current;
}	/* ggiGAFindNextTag */



ggiGA_resource_handle ggiGAFindFirstTag(ggiGA_resource_list reslist,
					ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle first = NULL;

	if (reslist == NULL) return NULL;
	if (handle == NULL) return NULL;

	LIB_ASSERT(ggiGAIsPresent(reslist, handle) == GALLOC_OK);

	current = reslist;
	while (current != NULL) {
		if (ggiGAIsFailed(current)) goto cont;

		if (ggiGACompareTag(current, handle)) {
			first = current;
			goto finish;
		}	/* if */

cont:
		current = current->next;
	}	/* if */

	LIB_ASSERT(current == NULL);
	LIB_ASSERT(first == NULL);
	LIB_ASSERT(!ggiGAIsFailed(first));

finish:
	return first;
}	/* ggiGAFindFirstTag */


ggiGA_resource_handle ggiGAFindLastTag(ggiGA_resource_list reslist,
				       ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle last = NULL;

	if (reslist == NULL) return NULL;
	if (handle == NULL) return NULL;

	LIB_ASSERT(ggiGAIsPresent(reslist, handle) == GALLOC_OK);

	current = reslist;
	while (current != NULL) {
		last = current;

		current = ggiGAFindNextTag(reslist, current);
	}	/* if */

	LIB_ASSERT(current == NULL);

	LIB_ASSERT(!ggiGAIsFailed(last));
	return last;
}	/* ggiGAFindLastTag */


/* Find the compound resource to which the first resource with the
   same type and tag belongs. */
ggiGA_resource_handle ggiGAFindCompoundByTag(ggiGA_resource_list reslist,
					     ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle compound = NULL;

	LIB_ASSERT(reslist != NULL);
	LIB_ASSERT(handle != NULL);

	current = reslist;
	while (current != NULL) {

		if (ggiGAIsCompoundHead(current)) {
			compound = current;

			/* It would be invalid for first 
			   resource not to be this. */
			LIB_ASSERT(compound != NULL);
		}	/* if */

		if (ggiGACompareTag(current, handle)) {
			LIB_ASSERT(compound != NULL);
			goto finish;
		}	/* if */

		current = current->next;
	}	/* while */

 finish:
	return compound;

}	/* ggiGAFindCompoundByTag */


int ggiGAIsLastTag(ggiGA_resource_list reslist, ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle tag = NULL;
 
	LIB_ASSERT(handle != NULL);

	if (ggiGA_TAG(handle) == 0) {
		/* handle is not tagged */
		return 1;
	}	/* if */

	current = reslist;
	while (current != NULL)  {
		if (ggiGAIsFailed(current)) goto cont;
		if (current == handle) goto cont;

		if (ggiGACompareTag(current, tag)) {
			tag = current;
			goto finish;
		}	/* if */
cont:
		current = current->next;
	}	/* while */

	LIB_ASSERT(current == NULL);

finish:
	return (tag != NULL) ? 0 : 1;
}	/* ggiGAIsLastTag */


int ggiGASetTag(ggiGA_resource_handle handle, int tag)
{
	LIB_ASSERT(handle != NULL);
	LIB_ASSERT((tag & GA_STATE_TAG_MASK) == tag);
	LIB_ASSERT(tag >= 0);

	handle->res_state |= (tag & GA_STATE_TAG_MASK);
	return GALLOC_OK;
}	/* ggiGASetTag */


int ggiGAGetTag(ggiGA_resource_handle handle)
{
	LIB_ASSERT(handle != NULL);

	return ggiGA_TAG(handle);
}	/* ggiGAGetTag */


int ggiGASetAutoTag(ggiGA_resource_list reslist, ggiGA_resource_handle handle)
{
        ggiGA_resource_handle current = NULL;
	int tag;
	int rc;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(reslist != NULL);

	rc = ggiGAIsPresent(reslist, handle);
	if (rc != GALLOC_OK) return rc;

	rc = ggiGAGetTag(handle);
	if (rc) return rc;

	for (tag = 1; ((tag & GA_STATE_TAG_MASK) == tag); tag++) {
        	current = reslist;
		while (current != NULL) {
			if (tag == ggiGA_TAG(current)) break;
			current = current->next;
		}	/* while */
		if (current == NULL) break;
        }       /* for */

	if ((tag & GA_STATE_TAG_MASK) != tag) {
		/* no more tags available */
		return 0;
	}	/* if */

	rc = ggiGASetTag(handle, tag);
	LIB_ASSERT(rc == GALLOC_OK);

	return tag;
}	/* ggiGASetAutoTag */


int ggiGASetAutoTagCompound(ggiGA_resource_list reslist,
			    ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	int rc;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(reslist != NULL);

	current = handle;

	rc = ggiGAIsPresent(reslist, current);
	if (rc != GALLOC_OK) return rc;
	if (!ggiGAIsCompoundHead(current)) return GALLOC_EFAILED;

	rc = ggiGAGetTag(current);
	if (rc == 0) {
		rc = ggiGASetAutoTag(reslist, current);
		if (rc == 0) return 0;
	}	/* if */

	while (ggiGAHasAttachedSeeAboves(reslist, current)) {
		ggiGASetTag(current, rc);
		current = current->next;
	}	/* while */

	return rc;
}	/* ggiGASetAutoTagCompound */
