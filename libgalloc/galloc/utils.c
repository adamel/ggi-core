/*
******************************************************************************

   LibGalloc: utility functions for list manipulation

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

#include <string.h>

/* Docs for functions listed here are in the ggi/internal/galloc.h or
 * ggi/internal/galloc_ops.h headers, or in the API docs.
 */

int ggiGAIsPresent(ggiGA_resource_list list, ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;

	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;

	current = list;
	while (current != NULL) {
		if (current == handle) return GALLOC_OK;
		current = current->next;
	}	/* while */

	/* There was no such resource */
	return GALLOC_EUNAVAILABLE;
}	/* ggiGAIsPresent */


ggiGA_resource_handle ggiGAPropsHandle(ggiGA_resource_list list, 
				       ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;

	if (handle == NULL) return NULL;

	current = list;
	while (current != NULL) {
		if (current->props == handle->props) break;
		current = current->next;
	}	/* while */

	return current;
}	/* ggiGAPropsHandle */


int ggiGAFreeDetachedHandle(ggiGA_resource_list list, 
			     ggiGA_resource_handle *handle) 
{
	int rc = 0;

	if (ggiGAPropsHandle(list, handle[0]) == NULL) {
		if (handle[0]->props) {
			free(handle[0]->props);
			rc |= 1;
		}	/* if */

		if (handle[0]->priv) {
			free(handle[0]->priv);
			rc |= 2;
		}	/* if */
	}	/* if */

	free(handle[0]);
	handle[0] = NULL;

	return rc;
}	/* ggiGAFreeDetachedHandle */


int ggiGATruncateList(ggiGA_resource_list list, ggiGA_resource_handle *handle)
{
	ggiGA_resource_handle next = NULL;
	ggiGA_resource_handle current = NULL;
	int rc;

	if (handle == NULL) return GGI_EARGINVAL;
	if (handle[0] == NULL) return GGI_EARGINVAL;

	/* ggiGAIsPresent will check that list != NULL */
	rc = ggiGAIsPresent(list, handle[0]);
	if (rc != GALLOC_OK) return rc;

	current = handle[0];
	while (current != NULL) {
		if (ggiGAPropsHandle(list, current) == current) {
			if (current->props) free(current->props);
			if (current->priv)  free(current->priv);
		}	/* if */

		current = current->next;
	}	/* while */

	current = handle[0];
	while (current != NULL) {

		next = current->next;
		free(current);
		current = next;
	}	/* while */

	handle[0] = NULL;

	return GALLOC_OK;
}	/* ggiGATruncateList */


int ggiGAEmptyList(ggiGA_resource_list *list)
{
	if (list[0] == NULL) return 0; /* Already an empty list */
	return ggiGATruncateList(list[0], list);
}	/* ggiGAEmptyList */


int ggiGAEmptyFailures(ggiGA_resource_list *list)
{
	int rc = GALLOC_OK;
	ggiGA_resource_handle current = NULL;

	if (list == NULL) return GGI_EARGINVAL;
	if (list[0] == NULL) return GGI_EARGINVAL;

	if (ggiGAIsFailed(list[0])) {
		rc = ggiGAEmptyList(list);
		goto done;
	}	/* if */

	current = list[0];
	while (current->next != NULL) {

		if (ggiGAIsFailed(current->next)) {
			rc = ggiGATruncateList(list[0], &(current->next));
			goto done;
		}	/* if */

		current = current->next;
	}	/* while */
 done:
	return rc;
}	/* ggiGAEmptyFailures */


int ggiGACopyProps(ggiGA_resource_handle from_handle,
		   ggiGA_resource_handle to_handle)
{
	LIB_ASSERT(from_handle != NULL);
	LIB_ASSERT(to_handle != NULL);
	LIB_ASSERT(from_handle->props != NULL);

	if (from_handle->props == NULL) return GGI_EARGINVAL;

	if (to_handle->props == NULL) {
		to_handle->props = malloc(sizeof(struct ggiGA_resource_props));
		if (!to_handle->props) return GGI_ENOMEM;
	}	/* if */

	memcpy(to_handle->props, from_handle->props,
		sizeof(struct ggiGA_resource_props));
	return GALLOC_OK;
}	/* ggiGACopyProps */


int ggiGACopyPriv(ggiGA_resource_handle from_handle,
		  ggiGA_resource_handle to_handle)
{
	LIB_ASSERT(from_handle != NULL);
	LIB_ASSERT(to_handle != NULL);
	LIB_ASSERT(from_handle->priv != NULL);

	if (from_handle->priv == NULL) return GGI_EARGINVAL;

	if (to_handle->priv == NULL) {
		to_handle->priv = malloc(from_handle->priv_size);
		if (!to_handle->priv) return GGI_ENOMEM;	
		to_handle->priv_size = from_handle->priv_size;
	}	/* if */
	if (to_handle->priv_size != from_handle->priv_size) {
		to_handle->priv = realloc(from_handle->priv,
					  from_handle->priv_size);
		if (!to_handle->priv) return GGI_ENOMEM;	
		to_handle->priv_size = from_handle->priv_size;
	}	/* if */

	LIB_ASSERT(from_handle->priv_size == to_handle->priv_size);
	memcpy(to_handle->priv, from_handle->priv, from_handle->priv_size);

	return GALLOC_OK;
}	/* ggiGACopyPriv */


int ggiGACopy2New(ggiGA_resource_handle in, ggiGA_resource_handle *out)
{
	int rc = GALLOC_OK;
	ggiGA_resource_handle tmp = NULL;
	if (out == NULL) return GGI_EARGINVAL;

	if (in == out[0]) {
		/* don't copy yourself */
		return GALLOC_OK;
	}	/* if */

	out[0] = tmp = calloc(1, sizeof(struct ggiGA_resource));
	if (!tmp) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */

	memcpy(tmp, in, sizeof(struct ggiGA_resource));
	tmp->next = NULL;	
	tmp->priv = NULL;
	tmp->props = NULL;

	if (in->priv != NULL) {
		rc = ggiGACopyPriv(in, tmp);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) goto err1;
	}	/* if */

	if (in->props != NULL) {
		rc = ggiGACopyProps(in, tmp);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) goto err2;
	}	/* if */


	LIB_ASSERT(rc == GALLOC_OK);
	return rc;

err2:
	if (tmp->priv)  free(tmp->priv);
err1:
	free(tmp);
	out[0] = NULL;
err0:
	return rc;
}	/* ggiGACopy2New */


int ggiGACopy(ggiGA_resource_handle in, ggiGA_resource_handle out)
{
	int rc = GALLOC_OK;
	ggiGA_resource_handle next = NULL;

	if (out == NULL) return GALLOC_EFAILED;

	if (in == out) {
		/* don't copy yourself */
		return GALLOC_OK;
	}	/* if */

	/* Save pointer to next handle */
	next = out->next;
	memcpy(out, in, sizeof(struct ggiGA_resource));

	/* Restore pointer to next handle */
	out->next = next;


	if (in->priv != NULL) {
		rc = ggiGACopyPriv(in, out);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) goto err0;
	}	/* if */

	if (in->props != NULL) {
		rc = ggiGACopyProps(in, out);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) goto err1;
	}	/* if */

	return GALLOC_OK;

err1:
	if (out->priv)  free(out->priv);
err0:
	return GGI_ENOMEM;
}	/* ggiGACopy */


int ggiGACopyNoProps(ggiGA_resource_handle in, ggiGA_resource_handle *out)
{
	ggiGA_resource_handle tmp = NULL;

	if (out == NULL) return GGI_EARGINVAL;

	if (in == out[0]) {
		/* don't copy yourself */
		return GALLOC_OK;
	}	/* if */

	out[0] = tmp = calloc(1, sizeof(struct ggiGA_resource));
	if (!tmp) return GGI_ENOMEM;

	memcpy(tmp, in, sizeof(struct ggiGA_resource));

	tmp->next  = NULL;
	tmp->props = NULL;
	tmp->priv  = NULL;

	return GALLOC_OK;
}	/* ggiGACopyNoProps */


int ggiGAAddMutual(ggiGA_resource_list list, ggiGA_resource_handle *handle)
{
	int rc = GALLOC_OK;
	ggiGA_resource_handle result;

	if (ggiGAIsPresent(list, handle[0]) != GALLOC_OK) {
		return GGI_EARGINVAL;
	}	/* if */

	rc = ggiGACopyNoProps(handle[0], &result);
	if (rc != GALLOC_OK) goto err1;

	result->props = handle[0]->props;
	result->priv = handle[0]->priv;

	result->next = NULL;

	/* Indicate that this resource has not been checked yet,
	 * even though it may be flagged active.
	 */
	ggiGAFlagFailed(result);

	/* We know that &list will not be changed, because we know
	 * It is not empty.  (As long as noone changes AppendList's behavior.)
	 */
	rc = ggiGAAppendList(result, &list);

	handle[0] = result;

	LIB_ASSERT(rc == GALLOC_OK);

	return GALLOC_OK;

 err1:
	if (handle != NULL) handle[0] = NULL;
	return GGI_ENOMEM;
}	/* ggiGAAddMutual */


int ggiGAAppend(ggiGA_resource_handle handle, ggiGA_resource_list *list)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle tmp = NULL;

	if (list == NULL) return GGI_EARGINVAL;

	LIB_ASSERT(handle != NULL);

	ggiGACopy2New(handle, &tmp);
	tmp->next = NULL;

	if (list[0] == NULL) {
		/* Oops! - The first element in this list! */
		list[0] = tmp;
		goto exit;
	}	/* if */

	current = list[0];
	while (current->next != NULL) {
		current = current->next;
	}	/* while */

	current->next = tmp;

exit:
	return GALLOC_OK;
}	/* ggiGAAppend */


int ggiGAPrepend(ggiGA_resource_handle handle, ggiGA_resource_list *list)
{
	ggiGA_resource_handle tmp = NULL;

	if (list == NULL) return GGI_EARGINVAL;

	LIB_ASSERT(handle != NULL);

	ggiGACopy2New(handle, &tmp);
	tmp->next = NULL;

	if (list[0] == NULL) {
		/* Oops! - The first element in this list! */
		list[0] = tmp;
		goto exit;
	}	/* if */

	tmp->next = list[0];
	list[0] = tmp;

exit:
	return GALLOC_OK;
}	/* ggiGAPrepend */




int ggiGARemove(ggiGA_resource_list *list, ggiGA_resource_handle *handle)
{
	int rc = GALLOC_OK;
	ggiGA_resource_handle curr = NULL;
	ggiGA_resource_handle res;

	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;

	/* Obviously, you cannot remove anything from empty list */
	if (list[0] == NULL) return GALLOC_EUNAVAILABLE;

	rc = ggiGAIsPresent(list[0], handle[0]);
	if (rc != GALLOC_OK) {
		/* not present in list */
		return GALLOC_EUNAVAILABLE;
	}	/* if */

	curr = list[0];
	res = handle[0];

	/* Special case so below code will work. */
	if (curr == res) {
		/* They want to remove the head */
		list[0] = curr->next;
		curr->next = NULL;
		ggiGAFreeDetachedHandle(list[0], &curr);
		goto exit;
	}	/* if */

	/* We know at this point that the head will stay. */
	while (curr->next != NULL) {

		/* There are at least two left. */
		if (res == curr->next) goto cont;

		curr = curr->next;
	}	/* while */

	goto err0;

 cont:
	/* Perform bypass operation */
	curr->next = curr->next->next;

	/* Make into one member list */
	res->next = NULL;

	/* Flushhh. */
	ggiGAFreeDetachedHandle(list[0], &res);

	if (handle != &(curr->next)) handle[0] = NULL;

 exit:
	return GALLOC_OK;

 err0:
	/* resource wasn't there to remove */
	return GALLOC_EUNAVAILABLE;
}	/* ggiGARemove */


int ggiGARemoveWithCAP(ggiGA_resource_list *list,
			ggiGA_resource_handle *handle)
{
	int rc = GALLOC_OK;

	LIB_ASSERT(list != NULL);
	LIB_ASSERT(list[0] != NULL);
	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(handle[0] != NULL);

	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;

	/* Obviously, you cannot remove anything from empty list */
	if (list[0] == NULL) return GALLOC_EUNAVAILABLE;

	rc = ggiGAIsPresent(list[0], handle[0]);
	if (rc != GALLOC_OK) {
		/* not present in list */
		rc = GALLOC_EUNAVAILABLE;
		goto exit;
	}	/* if */

	if (ggiGAIsCAP(handle[0]->next)) {
		rc = ggiGARemove(list, &(handle[0]->next));
		LIB_ASSERT(rc == GALLOC_OK);
	}	/* if */

	rc = ggiGARemove(list, handle);
	LIB_ASSERT(rc == GALLOC_OK);

exit:
	return rc;
}	/* ggiGARemoveWithCAP */


int ggiGACopyList(ggiGA_resource_list in, ggiGA_resource_list *out)
{
	int rc = GALLOC_OK;

	ggiGA_resource_handle res = NULL;
	ggiGA_resource_handle tail = NULL;

	if (out == NULL) return GGI_EARGINVAL;

	if (out[0] != NULL) {
		rc = ggiGAEmptyList(out);
		LIB_ASSERT(rc == GALLOC_OK);
	}	/* if */
	LIB_ASSERT(out[0] == NULL);

	/* Return Empty list (NULL) if given empty list. */
	if (in == NULL) goto exit;

	/* Do the first one */
	rc = ggiGACopy2New(in, &tail);
	if (rc != GALLOC_OK) goto err1;
	LIB_ASSERT(tail->next == NULL);

	out[0] = tail;
	res = in->next;
	while (res != NULL) {
		ggiGA_resource_handle tmp1 = NULL;

		LIB_ASSERT(tail != NULL);
		LIB_ASSERT(tail->next == NULL);

#if 0
		/* Buggy code! Prevent copying of properties
		 * of CAPs and stuff
		 */

		/* Detect mutual properties and duplicate them appropriately */
		tmp1 = ggiGAPropsHandle(in, res);
		LIB_ASSERT(tmp1 != NULL);
		if (tmp1 != res) {
			ggiGA_resource_handle tmp2;

			tmp2 = ggiGAHandle(out[0], in, tmp1);
			LIB_ASSERT(tmp2 != NULL);
			rc = ggiGACopyNoProps(res, &(tail->next));
			if (rc != GALLOC_OK) goto err2;
			tail->next->props = tmp2->props;
			tail->next->priv =  tmp2->priv;
		} else {
			rc = ggiGACopy2New(res, &(tail->next));
			if (rc != GALLOC_OK) goto err2;
		}	/* if */
#else
		rc = ggiGACopy2New(res, &(tail->next));
		if (rc != GALLOC_OK) goto err2;
#endif

		tail = tail->next;
		res = res->next;

	}	/* while */

 exit:
	return GALLOC_OK;

 err2:
	ggiGAEmptyList(out);

 err1:
	return GGI_ENOMEM;
}	/* ggiGACopyList */


int ggiGAAppendList(ggiGA_resource_list this, ggiGA_resource_list *tothis)
{
	ggiGA_resource_handle tmp;

	if (tothis == NULL) return GGI_EARGINVAL;

	if (tothis[0] == NULL) {
		tothis[0] = this;
		goto exit;
	}	/* if */

	tmp = tothis[0];
	while (tmp->next != NULL) tmp = tmp->next;
	tmp->next = this;
 exit:
	return GALLOC_OK;
}	/* ggiGAAppendList */


ggiGA_resource_handle ggiGAFindLastSeeabove(ggiGA_resource_list list,
					    ggiGA_resource_handle handle)
{
	if (handle == NULL) return NULL;
	if (ggiGAIsCAP(handle)) return NULL;

	while (1) {
		/* ggiGAIsCAP also checks for the NULL case */
		if (ggiGAIsCAP(handle->next)) {

			/* ggiGAIsSeeabove also checks for the NULL case. */
			if (!ggiGAIsSeeabove(handle->next->next)) {
				return handle;
			}	/* if */
			handle = handle->next->next;

		} else {
			/* ggiGAIsSeeabove also checks for the NULL case. */
			if (!ggiGAIsSeeabove(handle->next)) {
				return handle;
			}	/* if */

			handle = handle->next;
		}	/* if */
	}	/* while */

	/* Yes, we do not use the "list" parameter, we know. */

}	/* ggiGAFindLastSeeabove */



/* Finds and returns the handle of the first (successful) GA_RT_FRAME
 * resource. If the returned "handle" is NULL, then there is _no_
 * GA_RT_FRAME in the list, which should never happen.
 */
ggiGA_resource_handle ggiGAFindFirstMode(ggiGA_resource_list reslist)
{
	ggiGA_resource_handle current = NULL;

	LIB_ASSERT(reslist != NULL);

	current = reslist;
	while (current != NULL) {

		if (ggiGA_TYPE(current) != GA_RT_FRAME) goto onward;

		/* GA_RT_FRAMEs don't come in "seeabove" flavor */
		LIB_ASSERT(!(current->res_state & GA_STATE_SEEABOVE));

		/* GA_RT_FRAME might be a CAP, when the previous one failed */
		if (ggiGAIsCAP(current)) goto onward;
		if (ggiGAIsFailed(current)) goto onward;

		break;
onward:
		current = current->next;
	}	/* while */

	/* Should never fail. */
	LIB_ASSERT(current != NULL);

	return current;
}	/* ggiGAFindFirstMode */



/* Find the last successful GA_RT_FRAME resource before "handle" in
 * "reslist", or if "handle" is NULL the last in the entire list.  By "last
 * successful" we mean that if a failure is found before "handle", the search
 * returns NULL, not the last one that would have succeeded.
 */
ggiGA_resource_handle ggiGAFindLastMode(ggiGA_resource_list reslist,
					ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle result = NULL;

	LIB_ASSERT(reslist != NULL);

	current = reslist;
	while (current != NULL) {

		if (current == handle) goto finish;
		if (ggiGAIsFailed(current)) return NULL;
		if (ggiGA_TYPE(current) != GA_RT_FRAME) goto onward;

		/* GA_RT_FRAMEs don't come in "seeabove" flavor */
		LIB_ASSERT(!(current->res_state & GA_STATE_SEEABOVE));

		if (ggiGAIsCAP(current)) goto onward;

		result = current;
	onward:
		current = current->next;
	}	/* while */

finish:
	return result;
}	/* ggiGAFindLastMode */


/* Check that the values in a GA_RT_FRAME resource are not ridiculous,
   including comparing to those in its resource cap if present. */
int ggiGAModeCapSanity(ggiGA_resource_handle handle)
{
	LIB_ASSERT(handle != NULL);

	LIB_ASSERT (handle->priv != NULL);
	if (handle->priv == NULL) {
		return GALLOC_ESPECIFY;
	}	/* if */

	/* Do we have a cap? */
	if (!ggiGAIsCAP(handle->next)) {
		/* Nope. */
		return GALLOC_OK;
	}	/* if */

	LIB_ASSERT (ggiGAIsMotor(handle->next));
	if (!ggiGAIsMotor(handle->next)) {
		return GALLOC_EUNAVAILABLE;
	}	/* if */

	LIB_ASSERT (handle->next->props != NULL);
	if (handle->next->props == NULL) {
		return GALLOC_ESPECIFY;
	}	/* if */

	{
		struct ggiGA_mode *res, *cap;
		res = (struct ggiGA_mode *)(handle->priv);
		cap = (struct ggiGA_mode *)(handle->next->priv);
		GA_CAPCMP_ASSERT(mode.visible.x, >=);
		GA_CAPCMP_ASSERT(mode.visible.y, >=);
		GA_CAPCMP_ASSERT(mode.virt.x, >=);
		GA_CAPCMP_ASSERT(mode.virt.y, >=);
		GA_CAPCMP_ASSERT(mode.frames, >=);
		/* TODO: db.* */
	}	/* if */

	return GALLOC_OK;
}	/* ggiGAModeCapSanity */


/* Check that the values in a motor resource are not ridiculous,
 * including comparing to those in its resource cap if present. */
int ggiGAMotorCapSanity(ggiGA_resource_handle res)
{
	ggiGA_resource_handle cap = NULL;

	/* If this was called on a tank, then we presume this is a
	 * motor-only resource, and the caller will want to return
	 * GALLOC_EUNAVAILABLE rather than GALLOC_EFAILED */
	LIB_ASSERT (ggiGAIsMotor(res));
	if (!ggiGAIsMotor(res)) return GALLOC_EUNAVAILABLE;

	LIB_ASSERT (res->props != NULL);
	if (res->props == NULL) return GALLOC_ESPECIFY;
	/* More to check here?  Feilds that cannot be GGI_AUTO? */

	/* Now, do we have a cap? */
	if (!ggiGAIsCAP(res->next)) {
		/* Nope. */
		return GALLOC_OK;
	}	/* if */

	cap = res->next;
	LIB_ASSERT (ggiGAIsMotor(cap));
	if (!ggiGAIsMotor(cap)) return GALLOC_EUNAVAILABLE;
	LIB_ASSERT (cap->props != NULL);
	if (cap->props == NULL) return GALLOC_ESPECIFY;
	
	LIB_ASSERT((res->priv == NULL) || (cap->priv != NULL));
	if ((res->priv != NULL) && (cap->priv != NULL)) return GALLOC_EFAILED;
	
	GA_CAPCMP_ASSERT(props->qty, >=);
	GA_CAPCMP_ASSERT(props->sub.motor.pos_snap.x, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.pos_snap.y, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.size_snap.x, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.size_snap.y, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.grid_start.x, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.grid_start.y, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.grid_size.x, >=);
	GA_CAPCMP_ASSERT(props->sub.motor.grid_size.y, >=);
	GA_CAPCMP_ASSERT(props->sub.motor.mul_min.x, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.mul_min.y, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.mul_max.x, >=);
	GA_CAPCMP_ASSERT(props->sub.motor.mul_max.y, >=);
	GA_CAPCMP_ASSERT(props->sub.motor.div_min.x, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.div_min.y, <=);
	GA_CAPCMP_ASSERT(props->sub.motor.div_max.x, >=);
	GA_CAPCMP_ASSERT(props->sub.motor.div_max.y, >=);
	return GALLOC_OK;
	
}	/* ggiGAMotorCapSanity */


/* Check that the values in a tank resource are not ridiculous,
 * including comparing to those in its resource cap if present.
 */
int ggiGATankCapSanity(ggiGA_resource_handle res)
{
	/* TODO */
	return GALLOC_OK;
}	/* ggiGATankCapSanity */


/* Check that the values in a carb resource are not ridiculous,
 * including comparing to those in its resource cap if present.
 */
int ggiGACarbCapSanity(ggiGA_resource_handle res)
{
	/* TODO */
	return GALLOC_OK;
}	/* ggiGACarbCapSanity */


#if 0

int ggiGACompare(ggiGA_resource_handle handle1, ggiGA_resource_handle handle2)
{
  	void *priv_h1, *priv_h2;
  	struct ggiGA_resource_props *props_h1, *props_h2;
	int rc;

	if (handle1 == NULL) return GGI_EARGINVAL;
	if (handle2 == NULL) return GGI_EARGINVAL;

	priv_h1 = handle1->priv;	
	priv_h2 = handle2->priv;
	props_h1 = handle1->props;
	props_h2 = handle2->props;

	if ((props_h1 == NULL) && (props_h2 != NULL)) goto fail;
	if ((props_h2 == NULL) && (props_h1 != NULL)) goto fail;
	if (!((props_h1 == NULL) && (props_h2 == NULL)) && 
	    memcmp(props_h1, props_h2, sizeof(struct ggiGA_resource_props)))
		goto fail;

	if (handle1->priv_size != handle2->priv_size) goto fail;
	if ((priv_h1 == NULL) && (priv_h2 != NULL)) goto fail;
	if ((priv_h2 == NULL) && (priv_h1 != NULL)) goto fail;
	if (!((priv_h1 == NULL) && (priv_h2 == NULL)) && 
	    memcmp(priv_h1, priv_h2, handle1->priv_size))
		goto fail;

	rc = GALLOC_OK;
	handle1->priv = handle2->priv = handle1->props = handle2->props = NULL;
	if (memcmp(handle1, handle2, sizeof(struct ggiGA_resource)) != 0)
		rc = GALLOC_EFAILED;	

	handle1->priv = priv_h1;
	handle2->priv = priv_h2;
	handle1->props = props_h1;
	handle2->props = props_h2;

	if (rc != GALLOC_OK) goto fail;

	return GALLOC_OK;

fail:
	return GALLOC_EFAILED;
}	/* ggiGACompare */



/* ACTUALLY INTERNAL STUFF - not even useable by extensions
 *
 */


/* Search for a matching resource that can share with the given one.
 * ret_handle is NULL on failure.
 * If return value is > 0, then we have to allocate
 * ret-val * colordepth bytes to be able to share with.
 * Note, that the allocation process may fail (i.e. when there is
 * not enough space).
 */
int ggiGASearchShareable(ggi_visual_t vis, ggiGA_resource_list reslist,
			 ggiGA_resource_handle handle,
			 ggiGA_resource_handle *ret_handle)
{
	int rc;
	ggiGA_resource_handle res_current = NULL;


	int storage_unmask = 0;
	int state_unmask = 0;

	LIB_ASSERT(reslist != NULL);
	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(ret_handle != NULL);

	if (reslist == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;
	if (ret_handle == NULL) return GGI_EARGINVAL;

	GALLOCDPRINT_SHARE("%s:%s:%i: entered\n", DEBUG_INFO);

	LIB_ASSERT(!ggiGAIsShared(handle));

	if (!ggiGAIsShareable(handle)
	   || ggiGAIsCAP(handle) || ggiGAIsCarb(handle))
	{
		GALLOCDPRINT_SHARE("%s:%s:%i: handle is notshare, a cap or a carb\n", DEBUG_INFO);
		goto exit;
	}	/* if */

	if (handle->storage_share & GA_SHARE_FORCEDONTSHARE) {
		GALLOCDPRINT_SHARE("%s:%s:%i: handle has GA_SHARE_FORCEDONTSHARE\n", DEBUG_INFO);
		goto exit;
	}	/* if */


	/* Note: You can't use ggiGAHandle() here */

	/* Note: the "handle" -resource is in reqlist, but not in reslist
	 *	 It will be added to reslist by ggiGASet(), _after_ we
	 *	 finished here.
	 */

	/* Init... */
	res_current = reslist;

	state_unmask |= GA_STATE_NORESET;
	state_unmask |= GA_STATE_NOCHANGE;
	state_unmask |= GA_STATE_MODIFIED;
	state_unmask |= GA_STATE_SEEABOVE;

	storage_unmask |= GA_STORAGE_READONLY;
	storage_unmask |= GA_STORAGE_TRANSFER;
	storage_unmask |= GA_STORAGE_DIRECT;


	/* Go through the _reslist_
	 */
	while (res_current != NULL) {
		int storage1, storage2;
		int state1, state2;

		LIB_ASSERT(res_current != NULL);

		/* Attention:
		 *	Don't use ggiGACompare() to compare!
		 *	Some storage-bits may differ.
		 */

		if (!ggiGAIsShareable(res_current)
		   || ggiGAIsFailed(res_current))
		{
			goto cont;
		}	/* if */

		if (res_current == handle) {
			goto cont;
		}	/* if */


		GALLOCDPRINT_SHARE("%s:%s:%i: compare res_state: res_current: 0x%X, handle: 0x%X\n",
				DEBUG_INFO, res_current->res_state,
				handle->res_state);

		/* compare state */
		state1 = handle->res_state;
		state2 = res_current->res_state;

		state1 &= ~state_unmask;
		state2 &= ~state_unmask;

		if (state1 != state2) {
			goto cont;
		}	/* if */


		GALLOCDPRINT_SHARE("%s:%s:%i: compare storage_ok: res_current: 0x%X, handle: 0x%X\n",
				DEBUG_INFO, res_current->storage_ok,
				handle->storage_ok);

		/* compare storage */
		storage1 = handle->storage_ok;
		storage2 = res_current->storage_ok;

		/* unmask all storage-types, which doesn't matter
		 */
		storage1 &= ~storage_unmask;
		storage2 &= ~storage_unmask;

		if (storage1 != storage2) {
			goto cont;
		}	/* if */

		GALLOCDPRINT_SHARE("%s:%s:%i: call ggiGACheckIfShareable\n", DEBUG_INFO);

		/* Compare target and resource specific stuff */
		rc = ggiGACheckIfShareable(vis, handle, res_current);
		GALLOCDPRINT_SHARE("%s:%s:%i: return code of ggiGACheckIfShareable: %i\n", DEBUG_INFO, rc);
		if (rc < GALLOC_OK) goto cont;

		/* Success! */
		GALLOCDPRINT_SHARE("%s:%s:%i: exit successfully\n", DEBUG_INFO);
		ret_handle[0] = res_current;
		return rc;

cont:
		res_current = res_current->next;
	}	/* while */

exit:
	/* No proper resource */
	GALLOCDPRINT_SHARE("%s:%s:%i: exit - no proper shareable found\n", DEBUG_INFO);
	ret_handle[0] = NULL;
	return GALLOC_EFAILED;
}	/* ggiGASearchShareable */



/* Let the "toshare" -resource share with the "shareable" one.
 * Returns GALLOC_OK, when successful.
 */
int ggiGADoShare(ggiGA_resource_handle shareable,
		 ggiGA_resource_handle toshare)
{
	int rc = GALLOC_EFAILED;

	if (shareable == NULL) return GGI_EARGINVAL;
	if (toshare == NULL) return GGI_EARGINVAL;

	GALLOCDPRINT_SHARE("%s:%s:%i: entered\n", DEBUG_INFO);

	LIB_ASSERT(ggiGAIsShareable(shareable));
	LIB_ASSERT(ggiGAIsShareable(toshare));
	LIB_ASSERT(!(toshare->storage_share & GA_SHARE_FORCEDONTSHARE));
	LIB_ASSERT(!ggiGAIsFailed(toshare));


	GALLOCDPRINT_SHARE("%s:%s:%i: before sharing: toshare (%p): props (%p), priv (%p), priv_size (%i), vis: (%p)\n",
			DEBUG_INFO, toshare, toshare->props, toshare->priv,
			toshare->priv_size, toshare->vis);
	GALLOCDPRINT_SHARE("%s:%s:%i: shareable (%p): props (%p), priv (%p), priv_size (%i), vis: (%p)\n",
			DEBUG_INFO, shareable, shareable->props, shareable->priv,
			shareable->priv_size, shareable->vis);

	/* Free old data */
	free(toshare->props);
	free(toshare->priv);
	toshare->priv = toshare->props = NULL;
	toshare->priv_size = 0;

	/* We have to take care of some flags and other
	 * property stuff like the storage_ok -flag, we
	 * don't have to share blindy!
	 */
	toshare->props = shareable->props;
	toshare->priv = shareable->priv;
	toshare->priv_size = shareable->priv_size;
	toshare->vis = shareable->vis;

	/* We do this in case of GA_RT_*_DONTCARE */
	toshare->storage_ok |= (shareable->storage_ok & GA_STORAGE_STORAGE_MASK);

	GALLOCDPRINT_SHARE("%s:%s:%i: after sharing: toshare (%p): props (%p), priv (%p), priv_size (%i), vis: (%p)\n",
			DEBUG_INFO, toshare, toshare->props, toshare->priv,
			toshare->priv_size, toshare->vis);
	GALLOCDPRINT_SHARE("%s:%s:%i: shareable (%p): props (%p), priv (%p), priv_size (%i), vis: (%p)\n",
			DEBUG_INFO, shareable, shareable->props, shareable->priv,
			shareable->priv_size, shareable->vis);


	/* Never force a copy-on-write! Maybe the user wanna change
	 * all shared sprites at once, for example!
	 *
	 * The user has to set GA_SHARE_COPYONWRITE.
	 * Maybe it is set as default by ggiGAClearProperties()
	 */
	toshare->storage_share |= GA_SHARE_SHARED;
	toshare->res_count++;

	shareable->storage_share |= GA_SHARE_SHARED;
	shareable->res_count++;

	LIB_ASSERT(toshare->res_count >= 1);
	LIB_ASSERT(shareable->res_count > 1);

	GALLOCDPRINT_SHARE("%s:%s:%i: res_count: toshare (%i), shareable (%i)\n",
			DEBUG_INFO, toshare->res_count, shareable->res_count);


	rc = GALLOC_OK;
	GALLOCDPRINT_SHARE("%s:%s:%i: exit successfully\n", DEBUG_INFO);
	return rc;
}	/* ggiGADoShare */


/* Unshares the resource, so that it can be released as usual.
 */
int ggiGAUndoShare(ggiGA_resource_list list,
		   ggiGA_resource_handle handle)
{
	ggiGA_resource_handle current = NULL;
	int rc = GALLOC_EFAILED;

	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;

	/* not shared? */
	if (!ggiGAIsShared(handle)) return GALLOC_OK;
	LIB_ASSERT(ggiGAIsShared(handle));

	GALLOCDPRINT_SHARE("%s:%s:%i: entered\n", DEBUG_INFO);

	current = list;
	while (current != NULL) {
		struct ggiGA_resource_props *props = NULL;

		if (!ggiGAIsShared(current)) {
			goto cont;
		}	/* if */

		/* shared resource found
		 * now check, if it is shared with "handle"
		 */
		if ((current->priv != handle->priv)
		   || (current->props != handle->props))
		{
			goto cont;
		}	/* if */


		/* unshare properties */
		props = calloc(1, sizeof(struct ggiGA_resource_props));
		if (!props) return GGI_ENOMEM;

		GALLOCDPRINT_SHARE("%s:%s:%i: unshare here\n", DEBUG_INFO);
		memcpy(props, current->props,
			sizeof(struct ggiGA_resource_props));
		handle->props = props;

		/* This is necessary for the case of "copy-on-write"
		 */
		handle->storage_share &= ~GA_SHARE_SHARED;
		handle->props->storage_ok = handle->storage_ok;
		handle->props->storage_need = handle->storage_ok;
		handle->props->storage_share = handle->storage_share;

		/* When this cofuses ggiGARelease(), then we
		 * have to fix ggiGARelease()
		 */
		handle->priv = NULL;
		handle->priv_size = 0;
		handle->res_count = 1;

		GALLOCDPRINT_SHARE("%s:%s:%i: handle: storage_share: 0x%X,
				DEBUG_INFO, props (%p), priv: (%s),
				priv_size: (%i), res_count: (%i)\n",
				handle->storage_share, handle->props,
				handle->priv, handle->priv_size,
				handle->res_count);
		goto exit;

cont:
		current = current->next;
	}	/* while */

	/* No such resource! Should NEVER happen! */
	LIB_ASSERT(current != NULL);

	rc = GALLOC_EFAILED;

exit:
	GALLOCDPRINT_SHARE("%s:%s:%i: exit with return code: %i\n",
			DEBUG_INFO, rc);
	return rc;
}	/* ggiGAUndoShare */


/* Compares the two lists. Note, that list1 may have more list-members
 * than list2. Returns GALLOC_OK, if successfull.
 */
int ggiGACompareList(ggiGA_resource_list list1, ggiGA_resource_list list2)
{
	int rc = GALLOC_EFAILED;
	ggiGA_resource_handle current_list1 = NULL;
	ggiGA_resource_handle current_list2 = NULL;


	if (list1 == NULL) return GGI_EARGINVAL;

	if (list2 == NULL) {
		/* we have to assume, that the list2 has no elements yet
		 */
		return GALLOC_OK;
	}	/* if */

	current_list1 = list1;
	current_list2 = list2;
	while (current_list1 != NULL) {
		rc = ggiGACompare(current_list1, current_list2);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) return rc;

		current_list1 = current_list1->next;
		current_list2 = current_list2->next;

		if (current_list2 == NULL) break;
	}	/* while */


	return GALLOC_OK;
}	/* ggiGACompareList */

#endif
