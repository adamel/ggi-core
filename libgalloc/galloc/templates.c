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

			current->res_state |= (GA_STATE_NORESET | GA_STATE_NOCHANGE);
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

	lastmode = ggiGAFindLastMode(reqlist_tmp, NULL);
	LIB_ASSERT(lastmode != NULL);

	if (lastmode == NULL) {
		ggiGAEmptyList(&reqlist_tmp);
		return GALLOC_ESPECIFY;
	}       /* if */

	GALLOCDPRINT("Looks like a good reqlist, proceeding with check\n");

	/* First we give the check function a chance to malloc *checkstate
	   and do other initialization. */
	check(vis, NULL, NULL, NULL, NULL, &checkstate);

	current = reqlist_tmp;
	while (current != NULL) {

		/* Any failures mean we skip checking the rest of the list,
		   but we still must copy the rest of it to the results. */
		if (rc_stat != GALLOC_OK) goto skip;

		if (ggiGAIsCAP(current)) {
			/* Resource caps will have been processed by a 
			 * lookahead in the check callback.  So we merely
			 * append them to the result and continue. */
			LIB_ASSERT(current != reqlist_tmp);
			goto skip;
		}	/* if */

		/* Now that caps are eliminated -- find we a new compound? */
		if (ggiGAIsCompoundHead(current)) {
			compound = current;
		}	/* if */

		/* It would be invalid for a list to begin with a seeabove. */
		LIB_ASSERT(compound != NULL);
		
		/* Check if this resource has been tagged in order
		 * to renegotiate a previous one of same subtype.
		 */
		if (current->res_state & GA_STATE_TAG_MASK) {
			ggiGA_resource_handle tcomp, prev;

			tcomp = ggiGAFindCompoundByTag(reqlist_tmp,current);
			LIB_ASSERT(tcomp != NULL);
			prev = ggiGAFindPrevTag(reqlist_tmp, current);
			lastmode = ggiGAFindLastMode(reqlist_tmp, current);
			rc = check(vis, current, tcomp, 
				   prev, lastmode, &checkstate);

		} else {
			ggiGA_resource_handle lastmode;

			lastmode = ggiGAFindLastMode(reqlist_tmp, current);
			rc = check(vis, current, compound, 
				   NULL, lastmode, &checkstate);

		}	/* if */
		if (rc != GALLOC_OK) rc_stat = rc;

	skip:

		rc = ggiGAAppend(current, &reslist_tmp);
		LIB_ASSERT(rc == GALLOC_OK);

		current = current->next;
	}	/* while */


	/* Call to allow target to clean up *checkstate.  It 
	   also has an opportunity to fail the mode for any
	   reason not related to an individual resource. */
	rc = check(vis, NULL, NULL, NULL, NULL, &checkstate);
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


#if 0
	/* We assume, that the user has already called
	 * ggiGAGet() before. But note: reqlist_tmp may have
	 * more list-members than the internal list.
	 * So we check, if the first list-member of the internal
	 * list are equally to the reqlist_tmp -ones.
	 */
	rc = ggiGACompareList(reqlist_tmp,
			      LIBGGI_GALLOCEXT(vis)->current_reslist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) {
		/* wrong order of elements in reqlist_tmp
		 * or incomplete
		 */

		printf("%s:%s:%i: ggiGACompareList() failed!\n",
			DEBUG_INFO);

		return GALLOC_ESPECIFY;
	}	/* if */
#endif

	/* We are only concerned with the last GA_RT_FRAME resource. */
	lastmode = ggiGAFindLastMode(reqlist_tmp, NULL);
	LIB_ASSERT(lastmode != NULL);

	/* Give the target a first whack at/sneak preview of lastmode.
	 * Also, this is usually where *setstate gets malloced.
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

		if (ggiGAIsCAP(current)) goto cont;

		/* Resource caps should have been flagged as active
		 * and discarded above.
		 */
		LIB_ASSERT(!ggiGAIsCAP(current));

		/* GA_RT_FRAMEs will be dealt with last, below. 
		 * We take care of flagging these as nonresettable,
		 * but we cannot change the flags on lastmode because
		 * it still has to be set.
		 */
		if (current == lastmode) goto cont;
		if (ggiGAIsCAP(lastmode->next)) {
			goto cont;
		}	/* if */


		if (ggiGA_TYPE(current) == GA_RT_FRAME) {
			/* Make below code into ggiGAFlagActive
			 * (including the CAP stuff.)  Similar code
			 * fragments appear many times.
			 */
			current->res_state |= GA_STATE_NORESET;
			current->res_state |= GA_STATE_NOCHANGE;

			/* we also need to do this to a cap, if there is one */
			if (!ggiGAIsCAP(current->next)) {
				goto cont;
			}	/* if */

			current->next->res_state |= GA_STATE_NORESET;
			current->next->res_state |= GA_STATE_NOCHANGE;
			goto cont;
		}	/* if */

		/* Have we found a new compound? */
		if (ggiGAIsCompoundHead(current)) {
			compound = current;
		}	/* if */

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
		if (current->res_state & GA_STATE_TAG_MASK) {
			ggiGA_resource_handle lasttag, tcomp;

			/* This resource has been tagged in order to
			 * renegotiate a previous one of same subtype.  We
			 * only need to set the last one of these, but we
			 * need to "activate" them all so they don't get
			 * re-checked.
			 */
			lasttag = ggiGAFindLastTag(reqlist_tmp, current);
			LIB_ASSERT(lasttag != NULL);
			if (current != lasttag) {
				/* Get the cap, too, if there is one. */
				if (!ggiGAIsCAP(current->next)) {
					goto cont;
				}	/* if */

				goto cont;
			}	/* if */

			/* This is the one we need to set. */
			tcomp = ggiGAFindCompoundByTag(reqlist_tmp,current);
			LIB_ASSERT(tcomp != NULL);
			rc = set(vis, current, tcomp, lastmode, &setstate);

			LIB_ASSERT(rc == GALLOC_OK);
		} else {
			rc = set(vis, current, compound, lastmode, &setstate);
			LIB_ASSERT(rc == GALLOC_OK);
		}	/* if */

		if (rc != GALLOC_OK) {
			/* This should never happen. */
			current = current->next;
			continue;
		}	/* if */

cont:
		current->res_state |= GA_STATE_NORESET;
		current->res_state |= GA_STATE_NOCHANGE;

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

	lastmode->res_state |= GA_STATE_NORESET;
	lastmode->res_state |= GA_STATE_NOCHANGE;

	if (ggiGAIsCAP(lastmode->next)) {
		lastmode->next->res_state |= GA_STATE_NORESET;
		lastmode->next->res_state |= GA_STATE_NOCHANGE;
	}	/* if */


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
	ggiGA_resource_handle reqcurrent = NULL, reqlast = NULL;
	ggiGA_resource_handle rescurrent = NULL, reslast = NULL;
	ggiGA_resource_handle req = NULL;
	int rc = GALLOC_OK;

	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;
	if (handle[0] == NULL) return GALLOC_ESPECIFY;

	reqlist = list[0];
	req = handle[0];

	rc = ggiGAGet(vis, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);

	GALLOCDPRINT("reslist = %p\n", reslist);

	rc = ggiGAIsPresent(reqlist, req);
	if (rc != GALLOC_OK) {
		/* not in this list! */
		return GALLOC_EUNAVAILABLE;
	}	/* if */

	reqcurrent = reqlist;
	rescurrent = reslist;
	reslast = reqlast = NULL;
	while (reqcurrent != NULL) {

		if (rescurrent == NULL) {
			/* That happens, when releasing a
			 * failed resource...
			 */
			rc = GALLOC_EFAILED;
			goto cleanup;
		}	/* if */

		if (reqcurrent == req) break;

		reqlast = reqcurrent;
		reslast = rescurrent;
		reqcurrent = reqcurrent->next;
		rescurrent = rescurrent->next;

	}	/* while */

	/* When this fails, then there is a bug in ggiGAIsPresent() */
	LIB_ASSERT(reqcurrent != NULL);
	LIB_ASSERT(reqcurrent == req);


	/* All GA_RT_FRAMES are kept, since in order to
	 * change the mode you need to set() anyway.
	 */
	if (ggiGA_TYPE(rescurrent) == GA_RT_FRAME) goto cleanup;

	/* Caps cannot be freed separately; free the one above instead. */
	if (ggiGAIsCAP(rescurrent)) goto cleanup;


	printf("%s:%s:%i: Check-Point A\n", DEBUG_INFO);

	/* Decrease usage-counter */
	rescurrent->res_count--;
	if (rescurrent->res_count < 0) {
		/* Never allocated...?? */
		rescurrent->res_count = 0;
	}	/* if */

	/* Don't release if something is still using this. */
	if (rescurrent->res_count) {
		rc = GALLOC_OK;
		goto install;
	}	/* if */

	printf("%s:%s:%i: Check-Point B\n", DEBUG_INFO);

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


	printf("%s:%s:%i: Check-Point C\n", DEBUG_INFO);

	if (rescurrent->res_state & GA_STATE_TAG_MASK) {


		/* This resource has been tagged in order
		 * to share it with other handles or resources
		 * of various types.
		 */ 

		printf("%s:%s:%i: Check-Point D1\n", DEBUG_INFO);


		/* If we release a compound head, then we release it together
		 * with all attached seeaboves (and CAPs).
		 */
		if (ggiGAHasAttachedSeeAboves(reslist, rescurrent)) {
			ggiGA_resource_handle resnext = NULL;
			ggiGA_resource_handle reqnext = NULL;
			ggiGA_resource_handle restmp = NULL;
			ggiGA_resource_handle reqtmp = NULL;


			/* FIXME: This is a tagged compound resource!
			 * That means, we have to remove the other tagged
			 * resources, too.
			 */

			printf("%s:%s:%i: Check-Point D11\n", DEBUG_INFO);

			LIB_ASSERT(ggiGAIsCompoundHead(rescurrent));

			restmp = rescurrent;
			reqtmp = ggiGAHandle(
					LIBGGI_GALLOCEXT(vis)->current_reslist,
					reqlist, rescurrent);

			/* Now we allow the target to release internal state. */
			rc = release(vis, rescurrent);
			LIB_ASSERT(rc == GALLOC_OK);

			/* Remove CAP, if present */
			if (ggiGAIsCAP(rescurrent->next)) {
				resnext = restmp->next->next;
				reqnext = reqtmp->next->next;

				rc = ggiGARemove(&reslist, &restmp->next);
				LIB_ASSERT(rc == GALLOC_OK);
				rc = ggiGARemove(&reqlist, &reqtmp->next);
				LIB_ASSERT(rc == GALLOC_OK);

				restmp = resnext;
				reqtmp = reqnext;
			}	/* if */

			restmp = restmp->next;
			reqtmp = reqtmp->next;
			while (ggiGAIsSeeabove(restmp)) {
				resnext = restmp->next;
				reqnext = reqtmp->next;

				if (ggiGAIsLastTag(reslist, restmp)) {
					rc = release(vis, restmp);
					LIB_ASSERT(rc == GALLOC_OK);
				}	/* if */

				rc = ggiGARemove(&reslist, &restmp);
				LIB_ASSERT(rc == GALLOC_OK);
				rc = ggiGARemove(&reqlist, &reqtmp);
				LIB_ASSERT(rc == GALLOC_OK);

				reqtmp = reqnext;
				restmp = resnext;
			}	/* while */

			printf("%s:%s:%i: Check-Point D12\n", DEBUG_INFO);

		} else {
			printf("%s:%s:%i: Check-Point D2\n", DEBUG_INFO);

			if (ggiGAIsLastTag(reslist, rescurrent)) {
				printf("%s:%s:%i: Check-Point D3\n", DEBUG_INFO);

				rc = release(vis, rescurrent);
				LIB_ASSERT(rc == GALLOC_OK);
			}	/* if */
		}	/* if */

		list[0] = reqlist;
		goto install;
	} else {


		printf("%s:%s:%i: Check-Point E\n", DEBUG_INFO);

		/* If we release a compound head, then we release it together
		 * with all attached seeaboves (and CAPs).
		 */
		if (ggiGAHasAttachedSeeAboves(reslist, rescurrent)) {
			ggiGA_resource_handle resnext = NULL;
			ggiGA_resource_handle reqnext = NULL;
			ggiGA_resource_handle restmp = NULL;
			ggiGA_resource_handle reqtmp = NULL;


			LIB_ASSERT(ggiGAIsCompoundHead(rescurrent));

			printf("%s:%s:%i: Check-Point E1\n", DEBUG_INFO);

			restmp = rescurrent;
			reqtmp = ggiGAHandle(
					LIBGGI_GALLOCEXT(vis)->current_reslist,
					reqlist, rescurrent);

			/* Now we allow the target to release internal state. */
			rc = release(vis, rescurrent);
			LIB_ASSERT(rc == GALLOC_OK);

			printf("%s:%s:%i: Check-Point E2\n", DEBUG_INFO);

			/* Remove CAP, if present */
			if (ggiGAIsCAP(rescurrent->next)) {
				resnext = restmp->next->next;
				reqnext = reqtmp->next->next;

				rc = ggiGARemove(&reslist, &restmp->next);
				LIB_ASSERT(rc == GALLOC_OK);
				rc = ggiGARemove(&reqlist, &reqtmp->next);
				LIB_ASSERT(rc == GALLOC_OK);

				restmp = resnext;
				reqtmp = reqnext;
			}	/* if */

			printf("%s:%s:%i: Check-Point E3\n", DEBUG_INFO);

			restmp = restmp->next;
			reqtmp = reqtmp->next;
			while (ggiGAIsSeeabove(restmp)) {
				resnext = restmp->next;
				reqnext = reqtmp->next;

				if (ggiGAIsLastTag(reslist, restmp)) {
					rc = release(vis, restmp);
					LIB_ASSERT(rc == GALLOC_OK);
				}	/* if */

				rc = ggiGARemove(&reslist, &restmp);
				LIB_ASSERT(rc == GALLOC_OK);
				rc = ggiGARemove(&reqlist, &reqtmp);
				LIB_ASSERT(rc == GALLOC_OK);

				reqtmp = reqnext;
				restmp = resnext;
			}	/* while */
		} else {
			printf("%s:%s:%i: Check-Point E4\n", DEBUG_INFO);

			rc = release(vis, rescurrent);
			LIB_ASSERT(rc == GALLOC_OK);
		}	/* if */
	}	/* if */

	printf("%s:%s:%i: Check-Point F\n", DEBUG_INFO);

	if (rc != GALLOC_OK) {
		rc = GALLOC_EFAILED;
		goto cleanup;
	}	/* if */

	printf("%s:%s:%i: Check-Point G\n", DEBUG_INFO);


	if ((reslast == NULL) || (reqlast == NULL) ) {
		LIB_ASSERT((reslast == NULL) && (reqlast == NULL));

		printf("%s:%s:%i: Check-Point H1\n", DEBUG_INFO);

		/* This is the list head. */
		reqlist = reqlist->next;
		reslist = reslist->next;

		/* Remove cap if present. */
		if (ggiGAIsCAP(reqlist)) {
			printf("%s:%s:%i: Check-Point H2\n", DEBUG_INFO);

			LIB_ASSERT(reslist != NULL);
			LIB_ASSERT(ggiGAIsCAP(reslist));
			reqlist = reqlist->next;
			reslist = reslist->next;
		}	/* if */

		printf("%s:%s:%i: Check-Point H3\n", DEBUG_INFO);

	} else {
		printf("%s:%s:%i: Check-Point H4\n", DEBUG_INFO);

		if (rescurrent->next == NULL) {
			LIB_ASSERT(reqcurrent->next == NULL);

			ggiGARemove(&reqlist, &reqcurrent);
			ggiGARemove(&reslist, &rescurrent);

			goto install;
		}	/* if */

		printf("%s:%s:%i: Check-Point H5\n", DEBUG_INFO);

		/* All GA_RT_FRAMES are kept, since in order to
		 * change the mode you need to set() anyway.
		 */
		if (ggiGA_TYPE(rescurrent->next) == GA_RT_FRAME) goto install;

		printf("%s:%s:%i: Check-Point H6\n", DEBUG_INFO);

		reqlast->next = reqcurrent->next;
		reslast->next = rescurrent->next;

		/* Remove cap if present. */
		if (ggiGAIsCAP(reqlist->next)) {
			printf("%s:%s:%i: Check-Point H7\n", DEBUG_INFO);
			LIB_ASSERT(reslast->next != NULL);
			LIB_ASSERT(ggiGAIsCAP(reslast->next));
			reqlast->next = reqlast->next->next;
			reslast->next = reslast->next->next;
		}	/* if */

		printf("%s:%s:%i: Check-Point H8\n", DEBUG_INFO);
	}	/* if */


	printf("%s:%s:%i: Check-Point I\n", DEBUG_INFO);

	reqcurrent->next = NULL; ggiGAEmptyList(&reqcurrent);
	rescurrent->next = NULL; ggiGAEmptyList(&rescurrent);
	list[0] = reqlist;


 install:
	printf("%s:%s:%i: Check-Point INSTALL\n", DEBUG_INFO);
	LIB_ASSERT(rc == GALLOC_OK);
	rc = ggiGAEmptyList(&(LIBGGI_GALLOCEXT(vis)->current_reslist));
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGACopyList(reslist,
			   &(LIBGGI_GALLOCEXT(vis)->current_reslist));
	LIB_ASSERT(rc == GALLOC_OK);
	printf("%s:%s:%i: Check-Point INSTALL2\n", DEBUG_INFO);
	return rc;

 cleanup:
	printf("%s:%s:%i: Check-Point CLEANUP\n", DEBUG_INFO);
	LIB_ASSERT(rc == GALLOC_OK);
	ggiGAEmptyList(&reslist);
	printf("%s:%s:%i: Check-Point CLEANUP2\n", DEBUG_INFO);
	return rc;

}	/* ggiGARelease_template */
