/*
******************************************************************************

   LibGalloc: Templates for use by simpler extensions.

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
#include <ggi/internal/galloc_debug.h>
#include <ggi/ga_prop.h>
#include <stdio.h>
#include <string.h>

int ggiGACheck_template(ggi_visual_t vis, ggiGA_resource_list request,
			ggiGA_resource_list *result, GACheck_callback *check)
{
	ggiGA_resource_list reqlist_tmp = NULL;
	ggiGA_resource_list reslist_tmp = NULL;

	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle compound = NULL;
	ggiGA_resource_handle lastmode = NULL;
	ggiGA_resource_handle temp = NULL;	/* temporary resource */

	void *checkstate = NULL;

	int rc = GALLOC_OK;
	int rc_stat = GALLOC_OK;

	if (request == NULL) {

		/* ggiGAGet -- begin */

		if (result == NULL) return GGI_EARGINVAL;

		if (LIBGGI_GALLOCEXT(vis)->current_reslist == NULL) {
			/* Visual's mode either unset or ggiSetMode used */
			ggi_mode mode;
		
			/* This is where the mode resource magically appears */
			rc = ggiGetMode(vis, &mode);
			LIB_ASSERT(rc == GALLOC_OK);

			rc = ggiGAAddMode(vis,
				&(LIBGGI_GALLOCEXT(vis)->current_reslist),
				&mode, NULL, &current);

			ggiGAFlagActive(current);
			current->vis = vis;

			LIB_ASSERT(rc == GALLOC_OK);
			if (rc != GALLOC_OK) rc_stat = rc;
		}	/* if */

		rc = ggiGACopyList(LIBGGI_GALLOCEXT(vis)->current_reslist,
				   result);

		if (rc != GALLOC_OK) rc_stat = rc;
		LIB_ASSERT(rc == GALLOC_OK);
		goto finish;

		/* ggiGAGet -- end */

	}	/* if */

	/* Work with a copy */
	rc = ggiGACopyList(request, &reqlist_tmp);
	LIB_ASSERT(rc == GALLOC_OK);


	/* First we give the check function a chance to malloc *checkstate
	 * and do other initialization.
	 */
	check(vis, NULL, NULL, NULL, &checkstate);

	current = reqlist_tmp;
	while (current != NULL) {

		if (rc_stat != GALLOC_OK) goto skip;

		if (ggiGAIsCAP(current)) {
			/* Resource caps will have been processed by a 
			 * lookahead in the check callback.  So we merely
			 * append them to the result and continue.
			 */
			LIB_ASSERT(current != reqlist_tmp);
			goto skip;
		}	/* if */

		/* Now that caps are eliminated -- find we a new compound? */
		if (ggiGAIsCompoundHead(current)) {
			compound = current;
		}	/* if */

		/* It would be invalid for a list to begin with a seeabove. */
		LIB_ASSERT(compound != NULL);
		lastmode = ggiGAFindLastMode(reqlist_tmp, current);

		if (current->res_state & GA_STATE_NOCHANGE) {
			rc = ggiGACopy2New(current, &temp);
			LIB_ASSERT(rc == GALLOC_OK);
			LIB_ASSERT(temp != NULL);
			LIB_ASSERT(temp->next == current->next);

			rc = check(vis, temp, compound,
				lastmode, &checkstate);

			if (ggiGAIsFailed(temp) || ggiGAIsModified(temp)) {
				ggiGAFlagFailed(current);
			} else {
				/* merge values by copying them back
				 */
				ggiGACopy(temp, current);
			}	/* if */

			temp->next = NULL;
			ggiGAEmptyList(&temp);
			LIB_ASSERT(temp == NULL);
		} else {
			rc = check(vis, current, compound,
				lastmode, &checkstate);
		}	/* if */


		if (rc != GALLOC_OK) rc_stat = rc;
	skip:
		rc = ggiGAAppend(current, &reslist_tmp);
		LIB_ASSERT(rc == GALLOC_OK);

		current = current->next;
	}	/* while */

	/* Make sure the list had a GA_RT_FRAME in it. */
	lastmode = ggiGAFindLastMode(reqlist_tmp, NULL);
	if (lastmode == NULL) rc_stat = GALLOC_EFAILED;

	/* Call to allow target to clean up *checkstate.  It 
	 * also has an opportunity to fail the reqlist for any
	 * reason not related to an individual resource.
	 */
	rc = check(vis, NULL, NULL, NULL, &checkstate);
	if (rc != GALLOC_OK) rc_stat = rc;
	/* Make sure target didn't leak */
	LIB_ASSERT(checkstate == NULL);

	if (result != NULL) {
		if (request == result[0]) {
			rc = ggiGAEmptyList(result);
			LIB_ASSERT(rc == GALLOC_OK);
		}	/* if */
		rc = ggiGACopyList(reslist_tmp, result);
		LIB_ASSERT(rc == GALLOC_OK);
	} else {
		rc = ggiGAEmptyList(&reslist_tmp);
		LIB_ASSERT(rc == GALLOC_OK);
	}	/* if */

finish:
	rc = rc_stat;
	return rc;
}	/* ggiGACheck_template */



int ggiGASet_template(ggi_visual_t vis, ggiGA_resource_list request,
		      ggiGA_resource_list *result, GASet_callback *set)
{
	ggiGA_resource_list reqlist_tmp = NULL;
	ggiGA_resource_list reslist_tmp = NULL;

	ggiGA_resource_handle current = NULL;
	ggiGA_resource_handle compound = NULL;
	ggiGA_resource_handle lastmode = NULL;

	void *setstate = NULL;

	int rc = GALLOC_OK;


	LIB_ASSERT(request != NULL);

	if (request == NULL) {
		/* no resources specified */
		return GALLOC_ESPECIFY;
	}	/* if */

	/* Work with a copy. The trick is using the
	 * result-list of ggiGACheck() as the copy.
	 */
	rc = ggiGACheck(vis, request, &reqlist_tmp);
	if (rc != GALLOC_OK) {
		/* User forgot to check, so we behave like ggiGACheck. */
		if (result != NULL) {
			if (request == result[0]) {
				rc = ggiGAEmptyList(result);
				LIB_ASSERT(rc == GALLOC_OK);
			}	/* if */
			result[0] = reqlist_tmp;
		}	/* if */
		return rc;
	}	/* if */

	LIB_ASSERT(rc == GALLOC_OK);

	/* We are only concerned with the last GA_RT_FRAME resource. 
	 * Since we know that this reqlist passed CheckMode, we 
	 * know that all the resources have succeeded, so then 
	 * ggiGAFindLastMode must find the last mode in the list. 
	 */
	lastmode = ggiGAFindLastMode(reqlist_tmp, NULL);
	LIB_ASSERT(lastmode != NULL);

	/* Give the target a first whack at/sneak preview of lastmode.
	 * Also, this is usually where *setstate gets malloced, and the
	 * target is welcome to look ahead in the list to see any NORESET
	 * resources and factor them into the setstate, because those 
	 * will NOT be sent to the callback.
	 */
	rc = set(vis, lastmode, NULL, lastmode, &setstate);
	if (rc != GALLOC_OK) {
		LIB_ASSERT(setstate == NULL);
		return (rc);
	}	/* if */

	current = reqlist_tmp;
	while (current != NULL) {
		/* Has this resource already been activated? */
		if (current->res_state & GA_STATE_NORESET) goto cont;

		/* GA_RT_FRAMEs will be dealt with last, below. 
		 * We take care of flagging them as active here,
		 * but we don't change the flags on the last one
		 * in case there is some sort of failure.
		 */
		if (current == lastmode) goto cont;
		if (current == lastmode->next && ggiGAIsCAP(lastmode->next)) {
			goto cont;
		}	/* if */
		if (ggiGA_TYPE(current) == GA_RT_FRAME) goto setact;

		/* Sanity check -- CAPs should not get here, because the
		 * CAP should already have been flagged NORESET.
		 */
		LIB_ASSERT(!ggiGAIsCAP(current));
		if (ggiGAIsCAP(current)) goto setact;

		/* Have we found a new compound? */
		if (ggiGAIsCompoundHead(current)) {
			compound = current;
		}	/* if */

		rc = set(vis, current, compound, lastmode, &setstate);
		LIB_ASSERT(rc == GALLOC_OK);

#if 0
		/* Is resource shareable? */
		if (ggiGAIsShareable(current)) {
			ggiGA_resource_handle shandle = NULL;

			/* Search for a proper resource to share with */
			rc = ggiGASearchShareable(vis, reslist_tmp,
						  current, &shandle);
			if (rc < GALLOC_OK) {
				LIB_ASSERT(shandle == NULL);
				/* no matching resource found */
				goto set;
			}	/* if */

			LIB_ASSERT(shandle != NULL);

			if (rc > 0) {
				/* FIXME: We must do the reallocation
				 * process here. If it fails, then
				 * we can't share this resource.
				 */

				/* We assume, that the reallocation
				 * process failed as long as this is
				 * not done.
				 */
				goto set;
			}	/* if */

			/* We found a matching resource to share with */
			rc = ggiGADoShare(shandle, current);
			if (rc != GALLOC_OK) goto set;
			goto cont;
		}	/* if */

set:
#endif


		if (rc != GALLOC_OK) {
			/* This should never happen. */
			current = current->next;
			continue;
		}	/* if */

setact:
		ggiGAFlagActive(current);
		if (ggiGAIsCAP(current->next)) {
			ggiGAFlagActive(current->next);
		}	/* if */

cont:
		/* tack this onto the future internal resource-list */
		rc = ggiGAAppend(current, &reslist_tmp);
		LIB_ASSERT(rc == GALLOC_OK);

		current = current->next;
	}	/* while */

	/* Now, we send lastmode again, this time using the 
	 * result list's copy.
	 */
	lastmode = ggiGAHandle(reslist_tmp, reqlist_tmp, lastmode);
	LIB_ASSERT(lastmode != NULL);
	rc = set(vis, lastmode, NULL, lastmode, &setstate);

	/* Make sure target didn't leak. */
	LIB_ASSERT(setstate == NULL);
	LIB_ASSERT(rc == GALLOC_OK);

	ggiGAFlagActive(lastmode);
	if (ggiGAIsCAP(lastmode->next)) ggiGAFlagActive(lastmode->next);

	rc = ggiGAEmptyList(&reqlist_tmp);
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGAEmptyList(&(LIBGGI_GALLOCEXT(vis)->current_reslist));
	LIB_ASSERT(rc == GALLOC_OK);
	rc = ggiGACopyList(reslist_tmp,
			   &(LIBGGI_GALLOCEXT(vis)->current_reslist));
	LIB_ASSERT(rc == GALLOC_OK);

	if (result != NULL) {
		if (request == result[0]) {
			rc = ggiGAEmptyList(result);
			LIB_ASSERT(rc == GALLOC_OK);
		}	/* if */
		rc = ggiGACopyList(reslist_tmp, result);
		LIB_ASSERT(rc == GALLOC_OK);
	} else {
		rc = ggiGAEmptyList(&reslist_tmp);
		LIB_ASSERT(rc == GALLOC_OK);
	}	/* if */

	return rc;
}	/* ggiGASet_template */




int ggiGARelease_template(ggi_visual_t vis, ggiGA_resource_list *list,
			  ggiGA_resource_handle *handle, 
			  GARelease_callback *release)
{
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_list reqlist = NULL;
	ggiGA_resource_handle res = NULL;
	ggiGA_resource_handle req = NULL;
	int rc = GALLOC_OK;

	fprintf(stderr,"%s:%s:%i: check-point A\n", DEBUG_INFO);

	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;
	if (handle[0] == NULL) return GALLOC_ESPECIFY;

	reqlist = list[0];
	req = handle[0];

	rc = ggiGAGet(vis, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);

	GALLOCDPRINT("reslist = %p\n", reslist);

	fprintf(stderr,"%s:%s:%i: check-point B\n", DEBUG_INFO);

	rc = ggiGAIsPresent(reqlist, req);
	if (rc != GALLOC_OK) {
		/* not in this list! */
		rc = GALLOC_EUNAVAILABLE;
		goto cleanup;
	}	/* if */

	res = ggiGAHandle(reslist, reqlist, req);

	fprintf(stderr,"%s:%s:%i: check-point C\n", DEBUG_INFO);

	/* We have option of doing more thorough sanity checking here. */
	if (res == NULL) {
		rc = GALLOC_EFAILED;
		goto cleanup;
	}	/* if */

#if 0
	/* If shared... */
	if (ggiGAIsShared(rescurrent)) {
		/* ... then we unshare it without making a copy,
		 * so that we have a handle with no actual storage.
		 */
		rc = ggiGAUndoShare(reslist, rescurrent);
		LIB_ASSERT(rc == GALLOC_OK);
		if (rc != GALLOC_OK) {
			rc = GALLOC_EFAILED;
			goto install;
		}	/* if */
	}	/* if */
#endif

	fprintf(stderr,"%s:%s:%i: check-point D\n", DEBUG_INFO);

	fprintf(stderr,"%s:%s:%i: check-point E\n", DEBUG_INFO);

	/* Caps cannot be freed separately; user must free the one above. */
	if (ggiGAIsCAP(res)) goto cleanup;

	fprintf(stderr,"%s:%s:%i: check-point F\n", DEBUG_INFO);

	/* If we release a compound head, then we release it together
	 * with all attached seeaboves (and CAPs).  We release from the
	 * bottom of the compound upwards.
	 */
	if (ggiGAHasAttachedSeeAboves(reslist, res)) {
		ggiGA_resource_handle resnext = NULL;
		ggiGA_resource_handle tmp = NULL;


		fprintf(stderr,"%s:%s:%i: check-point G1\n", DEBUG_INFO);

		LIB_ASSERT(ggiGAIsCompoundHead(res));

		while (resnext != res) {
			fprintf(stderr,"%s:%s:%i: check-point G2\n", DEBUG_INFO);

			resnext = ggiGAFindLastSeeabove(reslist, res);

			/* All GA_RT_FRAMES are kept, since in order to
			 * change the mode you need to set() anyway.
			 */
			if (ggiGA_TYPE(resnext) == GA_RT_FRAME) goto install;

			fprintf(stderr,"%s:%s:%i: check-point G3\n", DEBUG_INFO);

			tmp = ggiGAHandle(
					LIBGGI_GALLOCEXT(vis)->current_reslist,
					reslist, resnext);

			fprintf(stderr,"%s:%s:%i: check-point G4\n", DEBUG_INFO);

			rc = release(vis, tmp);
			LIB_ASSERT(rc == GALLOC_OK);

			fprintf(stderr,"%s:%s:%i: check-point G5\n", DEBUG_INFO);

			tmp = ggiGAHandle(reqlist, reslist, resnext);
			rc = ggiGARemoveWithCAP(&reqlist, &tmp);
			LIB_ASSERT(rc == GALLOC_OK);

			fprintf(stderr,"%s:%s:%i: check-point G6\n", DEBUG_INFO);

			tmp = resnext;
			rc = ggiGARemoveWithCAP(&reslist, &tmp);
			LIB_ASSERT(rc == GALLOC_OK);

			fprintf(stderr,"%s:%s:%i: check-point G7\n", DEBUG_INFO);
		}	/* while */

	} else {
		ggiGA_resource_handle tmp;

		/* All GA_RT_FRAMES are kept, since in order to
		 * change the mode you need to set() anyway.
		 */
		if (ggiGA_TYPE(res) == GA_RT_FRAME) goto cleanup;

		fprintf(stderr,"%s:%s:%i: check-point H1\n", DEBUG_INFO);

		tmp = ggiGAHandle(LIBGGI_GALLOCEXT(vis)->current_reslist,
				reslist, res);

		fprintf(stderr,"%s:%s:%i: check-point H2\n", DEBUG_INFO);

		rc = release(vis, tmp);
		LIB_ASSERT(rc == GALLOC_OK);

		fprintf(stderr,"%s:%s:%i: check-point H3\n", DEBUG_INFO);
		fprintf(stderr,"reslist = %p, res = %p\n", reslist, res);

		rc = ggiGARemoveWithCAP(&reslist, &res);
		LIB_ASSERT(rc == GALLOC_OK);

		fprintf(stderr,"%s:%s:%i: check-point H4\n", DEBUG_INFO);

		rc = ggiGARemoveWithCAP(&reqlist, &req);
		LIB_ASSERT(rc == GALLOC_OK);

		fprintf(stderr,"%s:%s:%i: check-point H5\n", DEBUG_INFO);
	}	/* if */


 install:
	fprintf(stderr,"%s:%s:%i: check-point INSTALL\n", DEBUG_INFO);

	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGAEmptyList(&(LIBGGI_GALLOCEXT(vis)->current_reslist));
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGACopyList(reslist,
			   &(LIBGGI_GALLOCEXT(vis)->current_reslist));
	LIB_ASSERT(rc == GALLOC_OK);

	fprintf(stderr,"%s:%s:%i: check-point INSTALL2\n", DEBUG_INFO);
	return rc;

 cleanup:
	fprintf(stderr,"%s:%s:%i: check-point CLEANUP\n", DEBUG_INFO);

	LIB_ASSERT(rc == GALLOC_OK);
	ggiGAEmptyList(&reslist);

	fprintf(stderr,"%s:%s:%i: check-point CLEANUP2\n", DEBUG_INFO);
	return rc;

}	/* ggiGARelease_template */
