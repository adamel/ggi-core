/*
******************************************************************************

   LibGAlloc: Templates for use by simpler extensions.

   Copyright (C) 2001-2003 Christoph Egger	[Christoph_Egger@t-online.de]
   Copyright (C) 2001 Brian S. Julin	[bri@calyx.com]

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
#include <ggi/internal/galloc_int.h>
#include <ggi/ga_prop.h>
#include <stdio.h>
#include <string.h>

/* This function parses through a list, linking resources to one-another
 * in a manner that represents the tag groups found.
 */
int ggiGA_basic_parse_list(ggiGA_resource_list list)
{
	ggiGA_resource_handle cur, last, grep;

	cur = list;
	last = NULL;
	while (cur) {
		int variant_cur;

		/* Initialize resource by making it a 1-member list */
		ggiGATagGroupInit(cur);

		/* Caps get pointed to their owners. */
		if (ggiGAIsCap(cur)) {
			cur->left = cur->right = last;
			goto nextres1;
		}	/* if */
		variant_cur = 
			ggiGAIsMotor(cur) ? 1 : (ggiGAIsCarb(cur) ? 2 : 0);

		/* Pass # 1: Make double linked lists,
		 * one per variant, per tag, e.g. all motors
		 * with tag == 2 are put in a list, all carbs
		 * with tag == 2 are put in another list, etc.
		 */
		if (!ggiGA_TAG(cur)) goto taghead;
		grep = list;
		while ((grep != NULL) && (grep != cur)) {
			int variant_grep;

			if (ggiGAIsCap(grep)) goto nextgrep1;
			variant_grep = ggiGAIsMotor(grep) ? 1 : 
					(ggiGAIsCarb(grep) ? 2 : 0);

			/* Tag group heads link into the doubly linked list
			 * via their second set of pointers if their second
			 * tag matches.
			 */
			if ((variant_cur == variant_grep) &&
			    (ggiGAIsTagHead(grep)) &&
			    (ggiGAInTagGroup(cur, ((ggiGA_taghead_t)grep)->tag2)))
			{
				ggiGAAddTagHead(cur, grep);
#if 0
				ggiGA_taghead_t th;

				th = (ggiGA_taghead_t)grep;
				cur->left = grep;
				cur->right = th->right2;
				th->right2->left = cur;
				th->right2 = cur;
#endif
				break;
			}	/* if */

			if ((variant_cur == variant_grep) &&
			    ggiGA_TAG(cur) == ggiGA_TAG(grep))
			{
				ggiGATagGroupAdd(cur, grep);
#if 0
				cur->left = grep;
				cur->right = grep->right;
				grep->right->left = cur;
				grep->right = cur;
#endif
				break;
			}	/* if */
		nextgrep1:
			grep = grep->next;
		}	/* while */

	taghead:
		/* More or less repeat of the above code using the
		 * second link in the tag head as the starting point.
		 */
		if (ggiGAIsTagHead(cur)) {
			ggiGA_taghead_t th;

			th = (ggiGA_taghead_t)cur;
			if (!th->tag2) break;

			grep = list;
			while (grep && (grep != cur)) {
				int variant_grep;

				if (ggiGAIsCap(grep)) goto nextgrep2;
				variant_grep = ggiGAIsMotor(grep) ? 1 : 
					(ggiGAIsCarb(grep) ? 2 : 0);

				if ((variant_cur == variant_grep) &&
				    ggiGAInTagGroup(grep, th->tag2))
				{
					ggiGAAddTagHead(grep, cur);
#if 0
					th->left2 = grep;
					th->right2 = grep->right;
					grep->right->left = cur;
					grep->right = cur;
#endif
					break;
				}	/* if */
			nextgrep2:
				grep = grep->next;
			}	/* while */
		}	/* if */
	nextres1:
		last = cur;
		cur = cur->next;
	}	/* while */


	/* Pass 2: Find rings of carbs which have no Tag Group Head
	 * in them.  Link them to the ring of motors with the same 
	 * tag.  If the motor ring contains a tag group head, use that as
	 * the linking point.
	 */
	cur = list;
	while (cur) {
		int found;

		if (!ggiGAIsCarb(cur)) goto nextres2;

		/* Check if this carb has already been unlinked */
		if (!ggiGAIsCarb(cur->left)) goto nextres2;

		/* Check if there is a tag group head for this
		 * ring (Note: "for this ring", not "in this ring").
		 * What we are looking for is a tag group head 
		 * which is linked into the ring via it's second set of 
		 * pointers. Those linked in by the first set are just
		 * regular members of this tag group which happen to have
		 * a subordinate tag group, so they don't count.
		 */
		grep = cur;
		found = 0;
		do {
			if (grep->right->left != grep) {
				ggiGA_taghead_t th;

				th = (ggiGA_taghead_t)grep->right;
				LIB_ASSERT(ggiGAIsTagHead(grep->right));
				LIB_ASSERT(th->left2 == grep);
				LIB_ASSERT(th->tag2 == ggiGA_TAG(cur));
				LIB_ASSERT(ggiGA_TAG(grep) != ggiGA_TAG(cur));

				found = 1;
				break;
			}	/* if */
			grep = grep->right;
		} while (grep != cur);

		/* A tag group head was found for this ring, so we leave
		 * it alone. 
		 */
		if (found) goto nextres2;

		/* Now look for a matching motor ring */
		grep = list;
		found = 0;
		while (grep) {
			if (ggiGAIsMotor(grep) && 
			    (ggiGA_TAG(grep) == ggiGA_TAG(cur))) {
				found = 1;
				break;
			}	/* if */
			grep = grep->next;
		}	/* while */
		if (!found) goto nextres2;

		/* Look for a tag group head in the motor ring */
		found = 0;
		last = grep;
		do {
			if (grep->right->left != grep) {
				ggiGA_taghead_t th;

				th = (ggiGA_taghead_t)grep->right;
			 	LIB_ASSERT(ggiGAIsTagHead(grep->right));
				LIB_ASSERT(th->left2 == grep);
				LIB_ASSERT(th->tag2 == ggiGA_TAG(last));
				LIB_ASSERT(ggiGA_TAG(grep) != ggiGA_TAG(last));

				found = 1;
				break;
			}	/* if */
			grep = grep->right;
		} while (grep != last);
		last = grep;

		/* Point all the left hand pointers in the carb ring to
		 * the motor ring.  We know there are no tag group heads
		 * to worry about.
		 */
		grep = cur;
		do {
			grep->left = last;
			grep = grep->right;
		} while (grep != cur);

	nextres2:
		cur = cur->next;
	}	/* while */

	return 0;
}	/* ggiGA_basic_parse_list */



/* When we need to "start from the top" we copy the master haslist
 * back into a *pre-existing* copy of the haslist, without altering
 * the parsed list structure and keeping the pointers to the master
 * resources intact.
 */
static inline void reset_haslist(ggi_visual_t vis, 
				 ggiGA_resource_list haslist)
{
	struct ggiGA_resource res;
	ggiGA_resource_handle master;

	master = GA_HASLIST(vis);
	while (master) {
		memcpy(&res, haslist, sizeof(struct ggiGA_resource));
		if (haslist->props != NULL) {
			memcpy(haslist->props, master->props, 
			       sizeof(struct ggiGA_resource_props));
		}	/* if */
		if (haslist->priv != NULL) {
			memcpy(haslist->priv, master->priv, 
			       haslist->priv_size);
		}	/* if */

		memcpy(haslist, master, sizeof(struct ggiGA_resource));
		haslist->master = master;
		haslist->props  = res.props;
		haslist->priv   = res.priv;
		haslist->left   = res.left;
		haslist->right  = res.right;

		if ((res.res_type & GA_RT_FULLTYPE_MASK)
		    == GA_RT_RESLIST_TAGHEAD)
		{
			((ggiGA_taghead_t)haslist)->left2 =
			  ((ggiGA_taghead_t)&res)->left2;
			((ggiGA_taghead_t)haslist)->right2 =
			  ((ggiGA_taghead_t)&res)->right2;
		}	/* if */
		haslist->next   = res.next;

		master = master->next;
		haslist = haslist->next;
	}	/* while */
}	/* reset_haslist */


/* Approximately as above, for the reslist.
 */
static inline void reset_reqlist(ggiGA_resource_list origreq, 
				 ggiGA_resource_list reqlist)
{
	struct ggiGA_resource res;

	while (origreq) {
		memcpy(&res, reqlist, sizeof(struct ggiGA_resource));
		if (reqlist->props != NULL) {
			memcpy(reqlist->props, origreq->props, 
			       sizeof(struct ggiGA_resource_props));
		}	/* if */
		if (reqlist->priv != NULL) {
			memcpy(reqlist->priv, origreq->priv, 
			       reqlist->priv_size);
		}	/* if */

		memcpy(reqlist, origreq, sizeof(struct ggiGA_resource));
		reqlist->master = res.master;
		reqlist->props  = res.props;
		reqlist->priv   = res.priv;
		reqlist->left   = res.left;
		reqlist->right  = res.right;

		if ((res.res_type & GA_RT_FULLTYPE_MASK)
		    == GA_RT_RESLIST_TAGHEAD)
		{
			((ggiGA_taghead_t)reqlist)->left2 =
			  ((ggiGA_taghead_t)&res)->left2;
			((ggiGA_taghead_t)reqlist)->right2 =
			  ((ggiGA_taghead_t)&res)->right2;
		}	/* if */
		reqlist->next   = res.next;
		reqlist->res_state |= GA_STATE_FAILED;

		origreq = origreq->next;
		reqlist = reqlist->next;
	}	/* while */
}	/* reset_reqlist */


/* As above, but only do so for the named resource (in reqlist) */
static inline void reset_reqres(ggiGA_resource_list origreqlist, 
				ggiGA_resource_list reqlist,
				ggiGA_resource_handle req)
{
	struct ggiGA_resource res, *origreq;

	LIB_ASSERT(origreqlist != NULL);
	LIB_ASSERT(reqlist != NULL);
	LIB_ASSERT(req != NULL);

	origreq = ggiGAHandle(origreqlist, reqlist, req);
	LIB_ASSERT(origreq != NULL);

	memcpy(&res, req, sizeof(struct ggiGA_resource));
	if (req->props != NULL) {
		memcpy(req->props, origreq->props, 
			sizeof(struct ggiGA_resource_props));
	}	/* if */
	if (req->priv != NULL) {
		memcpy(req->priv, origreq->priv,  req->priv_size);
	}	/* if */

	memcpy(req, origreq, sizeof(struct ggiGA_resource));
	req->master = res.master;
	req->props  = res.props;
	req->priv   = res.priv;
	req->left   = res.left;
	req->right  = res.right;

	if ((res.res_type & GA_RT_FULLTYPE_MASK) == GA_RT_RESLIST_TAGHEAD) {
		((ggiGA_taghead_t)req)->left2 = ((ggiGA_taghead_t)&res)->left2;
		((ggiGA_taghead_t)req)->right2 = 
		  ((ggiGA_taghead_t)&res)->right2;
	}	/* if */

	req->next   = res.next;
	req->res_state |= GA_STATE_FAILED;
}	/* reset_reqres */


static void reset_state(ggi_visual_t vis, struct ggiGA_template_state *state,
                        void *privstate)
{
	if (LIBGGI_GALLOCEXT(vis)->reset_privstate &&
	    !(LIBGGI_GALLOCEXT(vis)->reset_privstate(vis, state, privstate)))
	{
		return;
	}	/* if */
}	/* reset_state */


static void migrate_state(ggi_visual_t vis, struct ggiGA_template_state *state,
			  void *privstate, ggiGA_resource_list from,
			  ggiGA_resource_list to)
{
	if (LIBGGI_GALLOCEXT(vis)->migrate_privstate &&
	    !(LIBGGI_GALLOCEXT(vis)->migrate_privstate(vis,state,
						       privstate,from,to)))
	{
		return;
	}	/* if */
}	/* migrate_state */


#define find_taghead(list, cthis) ggiGAFindTagHead(list, cthis)
#define find_compound(list,res) ggiGAFindCompoundHead(list, res)

/* This function checks to see if has in haslist, which is a proposed 
 * master resource for res in reslist, would place res in the "correct"
 * haslist tag group/compound as determined by resources which res 
 * is attached to.  The rules defining "correct" are a bit complex:
 */
static inline int do_fit(ggiGA_resource_list reqlist,
			 ggiGA_resource_handle req,
			 ggiGA_resource_list haslist,
			 ggiGA_resource_handle has)
{
	ggiGA_resource_handle has_tmp, req_tmp;

	/* All resources before req (e.g. resources which
	 * have already been checked) which are in req's 
	 * compound must have masters in the corresponding
         * compound in haslist (that is, the compound which
	 * has belongs to.)
	 *
	 * Since resources prior to this have succeeded
	 * this test already, it is only necessary to 
	 * do the following check:
	 */
	req_tmp = find_compound(reqlist, req);
	has_tmp = find_compound(haslist, has);

	if ((req_tmp != req) &&
	    (find_compound(haslist, req_tmp->master) != has_tmp)) return -1;

	/* All resources before and including req which are in 
	 * the same ring as req must have masters in the corresponding
         * ring in haslist (that is, the ring that has belongs to.)
	 *
	 * Since resources prior to this have succeeded
	 * this test already, it is only necessary to 
	 * check one such resource.  But first we must find it.
	 * (It cannot be the tag group head.)
	 */
	req_tmp = req;
	do {
		/* Skip past the tag group head of the ring. */
		if (ggiGA_TAG(req_tmp) != ggiGA_TAG(req)) {
			LIB_ASSERT(ggiGA_FULLTYPE(req_tmp) == GA_RT_RESLIST_TAGHEAD);
			req_tmp = ((ggiGA_taghead_t)req_tmp)->right2;
			continue;
		}	/* if */
		req_tmp = req_tmp->right;
		if (!ggiGAIsFailed(req_tmp)) break;
	} while (req_tmp != req);

	if (req_tmp == req) goto alone;
	has_tmp = has;
	do {
		if (req_tmp->master == has_tmp) break;

		/* Skip past the tag group head of the ring. */
		if (ggiGA_TAG(has_tmp) != ggiGA_TAG(has)) {
			LIB_ASSERT(ggiGA_FULLTYPE(has_tmp) == GA_RT_RESLIST_TAGHEAD);
			has_tmp = ((ggiGA_taghead_t)has_tmp)->right2;
			continue;
		}	/* if */
		has_tmp = has_tmp->right;
	} while (has_tmp != has);
	if (req_tmp->master != has_tmp) return -1;

	/* If the req's left pointer is pointing out if its ring, 
	 * we check to make sure that ring it is hooked to corresponds
	 * to the ring that has's left pointer points to.  (That is, 
	 * all the resources in that ring have masters which are in the 
	 * corresponding ring in haslist ring.
	 *
	 * Again, this test only applies to resources which have
	 * already passed a check; unchecked resources are ignored.
	 */
 alone:
	req_tmp = req->left;
	do {
		if (req_tmp == req) return GALLOC_OK; /* ring is 2-way */

		/* Skip past the tag group head of the ring. */
		if (ggiGA_TAG(req_tmp) != ggiGA_TAG(req)) {
			LIB_ASSERT(ggiGA_FULLTYPE(req_tmp) == GA_RT_RESLIST_TAGHEAD);
			req_tmp = ((ggiGA_taghead_t)req_tmp)->right2;
			continue;
		}	/* if */
		req_tmp = req_tmp->right;
	} while (req_tmp != req->left);

	/* Find a pointer in the ring that has already been checked */
	if (!ggiGAIsFailed(req->left)) goto skip;
	req_tmp = req->left;
	do {
		if (!ggiGAIsFailed(req_tmp)) break;

		/* Skip past the tag group head of the ring. */
		if (ggiGA_TAG(req_tmp) != ggiGA_TAG(req)) {
			LIB_ASSERT(ggiGA_FULLTYPE(req_tmp) == GA_RT_RESLIST_TAGHEAD);
			req_tmp = ((ggiGA_taghead_t)req_tmp)->right2;
			continue;
		}	/* if */
		req_tmp = req_tmp->right;
	} while (req_tmp != req->left);

	/* If there are no successful resources yet in that ring, we will
	 * give the requested resource the benefit of the doubt.
	 *
	 * However, right now this case is not handled elsewhere in the code, 
	 * so we complain.
	 */
	LIB_ASSERT(req_tmp != req->left /* beware: unchecked ring! */);
	if (req_tmp == req->left) return GALLOC_OK;
 skip:
	/* Finally, we look for its master in the haslist */
	has_tmp = has->left;
	do {
		if (req_tmp->master == has_tmp) break; 

		/* Simply traverse through the tag group heads of the ring. */
		if (ggiGA_TAG(has_tmp) != ggiGA_TAG(has)) {
			LIB_ASSERT(ggiGA_FULLTYPE(has_tmp) == GA_RT_RESLIST_TAGHEAD);
			has_tmp = ((ggiGA_taghead_t)has_tmp)->right2;
			continue;
		}	/* if */
		has_tmp = has_tmp->right;
	} while (has_tmp != has->left);
	if (req_tmp->master != has_tmp) return -1;

	return GALLOC_OK;
}	/* do_fit */



#define CALLBACK_ARGS \
ggi_visual_t vis,			\
ggiGA_resource_list reslist,		\
enum ggiGA_callback_command command,	\
ggiGA_resource_handle res,		\
ggiGA_resource_handle head,		\
ggiGA_taghead_t taghead,		\
ggiGA_resource_handle has,		\
struct ggiGA_template_state *state,	\
void *privstate

#define CALLBACK_PASSARGS \
vis, reslist, command, res, head, taghead, has, state, privstate

/* Callback return values: 
 * 0  = OK
 * bit 0 set  = storage/state allocations mangled, need to be reset/"rechecked"
 * bit 1 set  = resource props have been altered and need reset.
 * any other bits set = some other error also occurred.
 *
 * Some nuances:
 * GA_CB_MATCH should never return with bit 0 or 1 set.
 * GA_CB_PRECHECK and GA_CB_CHECK should never return with bit 0 set.
 * GA_CB_POSTCHECK, GA_CB_SET, GA_CB_RECHECK should normally return 0.
 */
static inline int do_callback(CALLBACK_ARGS) 
{
	ggiGA_reslist_callback *cb;
	cb = NULL;

	LIB_ASSERT(has != NULL);
	if (has->cbflags1 & command) {
		cb = has->cb1;
	} else if (has->cbflags2 & command) {
		cb = has->cb2;
	} else {
		int i = 0;

		do {
			if ((command >> i) & 1) break;
		} while (++i < 32);
		if (i >= 32) return GGI_EARGINVAL;
		cb = LIBGGI_GALLOCEXT(vis)->default_callbacks[i];
	}	/* if */

	if (cb == NULL) return 4;
	return cb(CALLBACK_PASSARGS);
}	/* do_callback */




int ggiGACheck_template (ggi_visual_t vis, 
			 ggiGA_resource_list request,
			 ggiGA_resource_list *result, 
			 struct ggiGA_template_state *state,
			 void *privstate)
{
	ggiGA_resource_list haslist = NULL;
	ggiGA_resource_list reqlist = NULL;

	ggiGA_resource_handle tmp1 = NULL;
	ggiGA_resource_handle tmp2 = NULL;
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_handle farthest = NULL;
	int at_farthest = 1;
	int need_reset = 0;

	int rc = GALLOC_OK;

	if (request == NULL) {

		/* ggiGAGet -- begin */

		if (result == NULL) return GGI_EARGINVAL;

		if (GA_RESLIST(vis) == NULL) {
			/* Visual's mode either unset or ggiSetMode used */
			ggi_mode mode;

			GALLOCDPRINT("Adding implicite GA_RT_FRAME\n");

			/* This is where the mode resource magically appears */
			rc = ggiGetMode(vis, &mode);
			LIB_ASSERT(rc == GALLOC_OK);

			tmp1 = NULL;
			rc = ggiGAAddMode(vis, &(GA_RESLIST(vis)),
					  &mode, NULL, &tmp1);
			LIB_ASSERT(rc == GALLOC_OK);
			if (rc != GALLOC_OK) return GALLOC_EFAILED;

			ggiGAFlagActive(tmp1);
			tmp1->vis = vis;

		}	/* if */

		rc = ggiGACopyList(GA_RESLIST(vis), result);
		LIB_ASSERT(rc == GALLOC_OK);
		return rc;

		/* ggiGAGet -- end */

	}	/* if */

	/* Make a copy of the haslist, with links back to the master copy. */
	rc = ggiGACopyList(GA_HASLIST(vis), &haslist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return rc;

	ggiGA_basic_parse_list(haslist);
	reset_haslist(vis, haslist);
	reset_state(vis, state, privstate);

	state->haslist = haslist;

	/* Make a copy of the request, with cleared master links. */
	rc = ggiGACopyList(request, &reqlist);
	LIB_ASSERT(rc == GALLOC_OK);

	if (rc != GALLOC_OK) return rc;
	ggiGA_basic_parse_list(reqlist);
	tmp1 = reqlist;
	while (tmp1 != NULL) {
		tmp1->master = NULL;
		tmp1 = tmp1->next;
	}	/* while */

#if 0
	reset_reqlist(request, reqlist);
	do {
		char *foo = NULL;

		ggiGAanprintf(vis, haslist, 9000, "", &foo);
		fprintf(stderr, "haslist = \n%s\n", foo);
		free(foo);
		foo = NULL;
		ggiGAanprintf(vis, reqlist, 9000, "", &foo);
		fprintf(stderr, "reqlist = \n%s\n", foo);
		free(foo);
	} while (0);
#endif

#define CALLBACK_REQ(_cbflag) do_callback(vis, reqlist, _cbflag, \
tmp2, compound, taghead, tmp2->master, state, privstate)

#define CALLBACK_HAS(_cbflag) do_callback(vis, haslist, _cbflag, \
tmp1, compound, taghead, tmp2, state, privstate)

	tmp1 = reqlist;
	reset_reqlist(request, reqlist);
	reset_haslist(vis, haslist);

	while (tmp1 != NULL) {
		ggiGA_taghead_t taghead = NULL;
		ggiGA_resource_handle compound = NULL;

		if (need_reset & 2) {
			reset_reqlist(request, reqlist);
			reset_haslist(vis, haslist);
			reset_state(vis, state, privstate);
			tmp2 = reqlist;

			while (tmp2 != tmp1) {
				taghead = find_taghead(reqlist, tmp2);
				compound = find_compound(reqlist, tmp2);

				if (tmp2->res_state & GA_STATE_NORESET) {
					goto nocheck1;
				}	/* if */

				rc = CALLBACK_REQ(GA_CB_MATCH);
				LIB_ASSERT(rc == GALLOC_OK);
				rc = CALLBACK_REQ(GA_CB_PRECHECK);
				LIB_ASSERT(rc == GALLOC_OK);
				rc = CALLBACK_REQ(GA_CB_CHECK);
				LIB_ASSERT(rc == GALLOC_OK);

			nocheck1:
				ggiGAFlagSuccess(tmp2);
				if (ggiGAIsCap(tmp2->next)) {
					ggiGAFlagSuccess(tmp2);
				}	/* if */

				rc = CALLBACK_REQ(GA_CB_POSTCHECK);
				LIB_ASSERT(rc == GALLOC_OK);

				tmp2 = ggiGAGetNextSkipCap(tmp2);
			}	/* while */
			need_reset &= ~3;
		}	/* if */

		if (need_reset & 1) {
			reset_state(vis, state, privstate);
			tmp2 = reqlist;

			while (tmp2 != tmp1) {
				taghead = find_taghead(reqlist, tmp2);
				compound = find_compound(reqlist, tmp2);
				rc = CALLBACK_REQ(GA_CB_RECHECK);
				LIB_ASSERT(rc == GALLOC_OK);

				tmp2 = ggiGAGetNextSkipCap(tmp2);
			}	/* while */
			need_reset &= ~1;
		}	/* if */

		taghead = find_taghead(reqlist, tmp1);
		compound = find_compound(reqlist, tmp1);
		tmp2 = (tmp1->master == NULL) ? haslist : tmp1->master->next;
		rc = 0;
		while (tmp2 != NULL) {
			if (rc & 2) {
				if (at_farthest) {
					/* Take a snapshot for the result */
					ggiGACopyList(reqlist, &reslist);
				}	/* if */
				reset_reqres(request, reqlist, tmp1);
				at_farthest = 2;
			}	/* if */
			if (rc & 1) {
				ggiGA_resource_handle tmp3;
				reset_state(vis, state, privstate);
				tmp3 = reqlist;
				while (tmp3 != tmp1) {
					taghead = find_taghead(reqlist,tmp3);
					compound = find_compound(reqlist,tmp3);
					rc = CALLBACK_REQ(GA_CB_RECHECK);
					LIB_ASSERT(rc == GALLOC_OK);

					tmp3 = ggiGAGetNextSkipCap(tmp3);
				}	/* while */
			}	/* if */

			rc = 0;
			if (CALLBACK_HAS(GA_CB_MATCH)) goto nexthas;
			if (tmp2->res_state & GA_STATE_NORESET) {
				goto nocheck2;
			}	/* if */

			rc = CALLBACK_HAS(GA_CB_PRECHECK);
			if (rc) goto nexthas;
			if (do_fit(reqlist, tmp1, haslist, tmp2)) {
				goto nexthas;
			}	/* if */

			rc = CALLBACK_HAS(GA_CB_CHECK);
			if (rc) goto nexthas;

		nocheck2:
			rc = CALLBACK_HAS(GA_CB_POSTCHECK);
			if (rc) goto nexthas;
			ggiGAFlagSuccess(tmp1);
			if (ggiGAIsCap(tmp1->next)) {
				ggiGAFlagSuccess(tmp1->next);
			}	/* if */
			tmp1->master = tmp2;
			break;

		nexthas:
			tmp2 = ggiGAGetNextSkipCap(tmp2);
		}	/* while */

		if (tmp2 == NULL) {	/* No match */
			if (at_farthest == 1) ggiGACopyList(reqlist, &reslist);
			if (rc & 2) {
				if (at_farthest) {
					/* Take a snapshot for the result */
					ggiGACopyList(reqlist, &reslist);
				}	/* if */
				reset_reqres(request, reqlist, tmp1);
				at_farthest = 2;
			}	/* if */

			if (rc & 1) {
				reset_state(vis, state, privstate);
				tmp2 = reqlist;
				while (tmp2 != tmp1) {
					taghead = find_taghead(reqlist,tmp2);
					compound = find_compound(reqlist,tmp2);
					rc = CALLBACK_REQ(GA_CB_RECHECK);
					LIB_ASSERT(rc == GALLOC_OK);

					tmp2 = ggiGAGetNextSkipCap(tmp2);
				}	/* while */
			}	/* if */

			if (tmp1 != reqlist) {
				tmp1->master = NULL;
				tmp2 = reqlist;
				while (tmp2->next != tmp1 &&
					(!ggiGAIsCap(tmp2->next) ||
					tmp2->next->next != tmp1))
				{
					tmp2 = tmp2->next;
				}	/* while */
			}	/* if */


			fprintf(stderr, "rolling back to %p\n", tmp2);
			tmp1 = tmp2;
			at_farthest = 0;
			if (tmp2 != NULL) {
				ggiGAFlagFailed(tmp2);
				taghead = find_taghead(reqlist, tmp1);
				compound = find_compound(reqlist, tmp1);
				tmp2 = tmp2->next;
				while (tmp2 != NULL) {
					tmp2->master = NULL;
					tmp2 = tmp2->next;
				}	/* while */

				LIB_ASSERT(tmp1->master != NULL);
				need_reset = do_callback(vis, reqlist, 
							 GA_CB_UNCHECK,
							 tmp1, compound, 
							 taghead, 
							 tmp1->master, 
							 state, privstate);
				if (tmp1->res_state & GA_STATE_MODIFIED) {
					reset_reqres(request, reqlist, tmp1);
				}	/* if */
			}	/* if */
		} else {
			if (at_farthest) {
				farthest = tmp1;
				/* Take a snapshot for the result */
				ggiGACopyList(reqlist, &reslist);
			} else if (tmp1 == farthest) {
				at_farthest = 1;
			}	/* if */

			tmp1 = ggiGAGetNextSkipCap(tmp1);
		}	/* if-else */
	}	/* while */
	if (tmp2 == NULL) rc = GALLOC_EUNAVAILABLE;

	/* Done with the copy of the request */
	migrate_state(vis, state, privstate, reqlist, reslist);
	ggiGAEmptyList(&reqlist);

	/* Now we build the result: reslist contains the list
	 * at the point that the most resources were successful.
	 * but all the resources in it have been altered, even if
	 * they had the GGI_GA_NOCHANGE flag set.  We copy the
	 * original reqlist and then copy the contents of the
	 * resources that should change into this list, and return
	 * it.
	 */
	if (result == NULL) goto out_noresult;

	/* Check for the handle-preserving special case. */
	if (request != result[0]) {
		ggiGACopyList(request, result);
	}	/* if */

	tmp1 = reslist;
	tmp2 = result[0];
	while (tmp1) {
		struct ggiGA_resource_props *props;
		ggiGA_resource_handle next;
		void *priv;

		/* The resource part is always copied */
		props = tmp2->props;
		priv  = tmp2->priv;
		next  = tmp2->next;
		memcpy (tmp2, tmp1, sizeof(struct ggiGA_resource));
		tmp2->props  = props;
		tmp2->priv   = priv;
		tmp2->next   = next;
		tmp2->right  = NULL;
		tmp2->left   = NULL;

		/* Master links provided for ggiGASet -- could be cleared 
		 * by target before handing back to user if we want to 
		 * be more opaque.
		 */
		if (tmp2->master) tmp2->master = tmp2->master->master;
		if (ggiGAIsTagHead(tmp2)) {
			((ggiGA_taghead_t)tmp2)->left2 = NULL;
			((ggiGA_taghead_t)tmp2)->right2 = NULL;
		}	/* if */
		if (tmp2->res_state & GA_STATE_NOCHANGE) goto nochange;
		if (props) memcpy(tmp2->props, tmp1->props, 
				  sizeof(struct ggiGA_resource_props));
		if (priv) memcpy(tmp2->priv, tmp1->priv, tmp2->priv_size);

	nochange:
		if (ggiGAIsFailed(tmp1)) break; /* Quit after first failure */
		tmp1 = tmp1->next;
		tmp2 = tmp2->next;
	}	/* while */

 out_noresult:

	do {
		char *foo = NULL;
		ggiGAanprintf(vis, reslist, 9000, "", &foo);
		fprintf(stderr, "internal res(ult)list = \n%s\n", foo);
		free(foo);
	} while (0);

	if (result && result[0]) {
		do {
			char *foo = NULL;
			ggiGAanprintf(vis, result[0], 9000, "", &foo);
	 		fprintf(stderr, "result = \n%s\n", foo);
			free(foo);
		} while (0);
	}	/* if */

	/* In case we are being called by the Set template, we need
	 * to allow any handles in the state to be translated. 
	 */
	if (result && result[0]) {
		migrate_state(vis, state, privstate, reslist, result[0]);
	}	/* if */

	ggiGAEmptyList(&reslist);
	return rc;
}	/* ggiGACheck_template */


int ggiGASet_template(ggi_visual_t vis,
		      ggiGA_resource_list request,
		      ggiGA_resource_list *result,
		      struct ggiGA_template_state *state,
		      void *privstate)
{
	ggiGA_resource_list reqlist = NULL;
	ggiGA_resource_list haslist = NULL;
	ggiGA_resource_list resultlist = NULL;
	int rc = GALLOC_OK;
	ggiGA_resource_handle tmp, compound, active, appendat;
	ggiGA_taghead_t taghead;

	LIB_ASSERT(request != NULL);
	if (request == NULL) return GALLOC_ESPECIFY;

	if (result != NULL) {
		resultlist = result[0];
	}	/* if */

	/* Decide if handle-preserving special case or not */
	if (request == resultlist) {
		reqlist = request; /* Work directly with user handles. */
	} else {
		ggiGACopyList(request, &reqlist); /* Work with a copy */
	}	/* if */


	/* Ignore/turn off GA_STATE_NOCHANGE_FLAGS */
	tmp = reqlist;
	while (tmp != NULL) {
		tmp->res_state &= ~GA_STATE_NOCHANGE;
		tmp = tmp->next;
	}	/* while */

	rc = ggiGACheck_template(vis, reqlist, &resultlist, state, privstate);

	if ((result != NULL) && (result[0] == NULL)) {
		result[0] = resultlist;
	}	/* if */

	/* Don't need this anymore (but don't empty result in special case.) */
	if (reqlist != request) ggiGAEmptyList(&reqlist);

	/* Just returning here gives identical behavior to ggiGACheck,
	 * except for handling of immutable resources.  No fuss, no muss.
	 */
	if (rc != GALLOC_OK) {
		goto err0;
	}

	/* request was cleaned of parsing results, so recreate them. */
	ggiGA_basic_parse_list(resultlist);

	/* We need the masters referred to by the resources in result */
	haslist = state->haslist;

	/* Nuance: currently when adding resources to the active
	 * list, the new resources must be at the end of the list,
	 * and the list must contain a copy of the active resources
	 * up to the point where the new resources begin.
	 *
	 * Even with these restrictions it is a bit tricky to
	 * figure out where the old resources end and the new
	 * ones begin, because new mutual resources will be flagged
	 * active also.  They can be told apart because their properties
	 * are at the same memory location.
	 */
	active = appendat = GA_RESLIST(vis);
	tmp = resultlist;
	while ((tmp != NULL) && (appendat != NULL)) {
		ggiGA_resource_handle mutual;

		if (!(tmp->res_state & GA_STATE_NORESET)) break;
		mutual = ggiGAPropsHandle(resultlist, tmp);
		if ((mutual != NULL) && (mutual != tmp) &&
		    (ggiGAPropsHandle(active, appendat)
		     != ggiGAHandle(active, resultlist, mutual))) break;
		tmp = tmp->next;
		appendat = appendat->next;
	};
	if (appendat != NULL) {
#warning Major BUG: GA_RESLIST(vis) is a broken pointer after the first mode has been set
		fprintf(stderr, "fixme: %s:%s:%d: Major BUG: GA_RESLIST(vis) is a broken pointer"
			"after the first mode has been set\n",
			DEBUG_INFO);
		ggiGAReleaseList(vis, GA_RESLIST(vis), &appendat);
	}	/* if */

#if 0
	do {
		char *foo = NULL;
		ggiGAanprintf(vis, GA_RESLIST(vis), 9000, "", &foo);
		fprintf(stderr, "posttruncate = \n%s\n", foo);
		free(foo);
	} while (0);

	do {
		char *foo = NULL;
		ggiGAanprintf(vis, resultlist, 9000, "", &foo);
		fprintf(stderr, "preset = \n%s\n", foo);
		free(foo);
	} while (0);
#endif

	tmp = resultlist;
	appendat = active = GA_RESLIST(vis);
	while (tmp != NULL) {
		if (ggiGAIsCap(tmp)) goto setact;

		taghead = find_taghead(resultlist, tmp);
		compound = find_compound(resultlist, tmp);

		LIB_ASSERT(tmp->master != NULL);
		rc = do_callback(vis, resultlist, GA_CB_SET,
				  tmp, compound, taghead,
				  tmp->master, state, privstate);
		GALLOCDPRINT("%s:%s:%d: do_callback() returned with rc = %i\n",
				DEBUG_INFO, rc);
		if (rc != GALLOC_OK) {
			ggiGAFlagFailed(tmp);
			break;
		}	/* if */
setact:
		tmp->vis = vis;
		if (appendat == NULL) {		/* New resource. */
			ggiGA_resource_handle tmp2;
			ggiGAFlagActive(tmp);

			tmp2 = ggiGAPropsHandle(resultlist, tmp);
			if (tmp2 == tmp) {
				ggiGAAppend(tmp, &active);
			} else {
				tmp2 = ggiGAHandle(active, resultlist, tmp2);
				ggiGAAddMutual(active, &tmp2);
				/* The new mutual is flagged failed. */
				ggiGAFlagSuccess(tmp2);
			}	/* if */
		}	/* if */

		tmp = tmp->next;
		if (appendat) appendat = appendat->next;
	}	/* while */
	GA_RESLIST(vis) = active;

	do {
		char *foo = NULL;
		ggiGAanprintf(vis, GA_RESLIST(vis), 9000, "", &foo);
		fprintf(stderr, "setresult = \n%s\n", foo);
		free(foo);
	} while (0);

	/* Clean up the result list for use by the caller, by removing parsed 
	 * state and master links which they have no business touching.
	 */
	tmp = resultlist;
	while (tmp) {
		struct ggiGA_resource_props *props;

		props = tmp->props;
		tmp->right  = NULL;
		tmp->left   = NULL;
		tmp->master = NULL;
		if (ggiGA_FULLTYPE(tmp) == GA_RT_RESLIST_TAGHEAD) {
			((ggiGA_taghead_t)tmp)->left2 = NULL;
			((ggiGA_taghead_t)tmp)->right2 = NULL;
		}	/* if */
		tmp = tmp->next;
	}	/* while */

	GALLOCDPRINT("%s:%s:%d: rc = %i\n", DEBUG_INFO, rc);
	if (rc != GALLOC_OK) {
		goto err0;
	}	/* if */

	return rc;

err0:
	if (result == NULL) {
		ggiGAEmptyList(&resultlist);
	}	/* if */
	return rc;
}	/* ggiGASet_template */




/* Default functions for callbacks implementing lowest common denominator */

/* The match function performs a basic type/bounds checking of the resource,
 * to see if it is just plain incompatible.  It does not alter the resource,
 * so it does not check any feilds that feed back suggestions.
 */
int ggiGA_default_match(CALLBACK_ARGS)
{
	/* Don't process NULLs or Caps */
	if (res == NULL || has == NULL) return 4;
	if (ggiGAIsCap(res) || ggiGAIsCap(has)) return 4;

	/* Check resource variant */
	if (((ggiGAIsCarb(res) << 1) | ggiGAIsMotor(res)) !=
	    ((ggiGAIsCarb(has) << 1) | ggiGAIsMotor(has))) return 4;

	/* Check resource type */
	if (ggiGA_TYPE(res) != ggiGA_TYPE(has)) return 4;
	if (ggiGA_SUBTYPE(res) && 
	    (ggiGA_SUBTYPE(res) != ggiGA_SUBTYPE(has))) return 4;

	/* Anything else to check at this stage? */

	return 0;
}	/* ggiGA_default_match */


/* The precheck callback checks values for basic compatibility,
 * and does send back suggestions... so, it picks up where the
 * match callback left off.  We know that any resource that gets 
 * to the precheck callback has succeeded the match callback.
 * However, we are still only checking for basic incompatibility,
 * so the availability of storage (or other allocatable quantities) 
 * are not checked, and the callback should not consider data from
 * other resources in the list (because do_fit has not yet been called.)
 */

int ggiGA_default_motor_precheck (CALLBACK_ARGS)
{
	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_motor_precheck */


int ggiGA_default_carb_precheck(CALLBACK_ARGS)
{
	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_carb_precheck */


int ggiGA_default_tank_precheck (CALLBACK_ARGS)
{
	ggiGA_resource_handle res_c = NULL;
	ggiGA_resource_handle has_c = NULL;
	struct ggiGA_resource_props *res_p, *has_p, *res_c_p, *has_c_p;
	struct ggiGA_tank_props *res_sp, *has_sp, *res_c_sp, *has_c_sp;
	int failed, altered;
	enum ggiGA_storage_type storage_mask_res, storage_mask_has;
	enum ggiGA_storage_type storage_mask;

	res_p = res->props; res_sp = &(res_p->sub.tank);
	has_p = has->props; has_sp = &(has_p->sub.tank);

	if (ggiGAIsCap(res->next)) {
		if (ggiGATankCapSanity(res) != GALLOC_OK) 
			return 4;
		res_c = res->next;
		res_c_p = res_c->props; res_c_sp = &(res_c_p->sub.tank);
	}	/* if */

	if (ggiGAIsCap(has->next)) {
		has_c = has->next;
		has_c_p = has_c->props; has_c_sp = &(has_c_p->sub.tank);
	}	/* if */
	
	failed = altered = 0;

	if ((res_c == NULL) && (has_c == NULL)) goto nocaps;
	if ((res_c != NULL) && (has_c != NULL)) goto bothcaps;
	if ((res_c != NULL) && (has_c == NULL)) goto rescap;
	if ((res_c == NULL) && (has_c != NULL)) goto hascap;

 nocaps:
	/* Compare graphtype with haslist */
	if (!(res_sp->gt & GT_DEPTH_MASK)) {
		if (has_sp->gt & GT_DEPTH_MASK) altered = 1;
		res_sp->gt |= has_sp->gt & GT_DEPTH_MASK;
	}	/* if */

	failed |= (has_sp->gt & GT_DEPTH_MASK) && 
	  ((res_sp->gt & GT_DEPTH_MASK) != (has_sp->gt & GT_DEPTH_MASK));
		
	fprintf(stderr, "Aa failed = %i altered = %i gth = %x gtr = %x\n", failed, altered, has_sp->gt, res_sp->gt);

	if (failed) { 
		altered = 1;
		res_sp->gt &= ~GT_DEPTH_MASK;
		res_sp->gt |= has_sp->gt & GT_DEPTH_MASK;
	}	/* if */
	
	if (!(res_sp->gt & GT_SCHEME_MASK)) {
		if (has_sp->gt & GT_SCHEME_MASK) altered = 1;
		res_sp->gt |= has_sp->gt & GT_SCHEME_MASK;
	}	/* if */

	failed |= (has_sp->gt & GT_SCHEME_MASK) &&
	  ((res_sp->gt & GT_SCHEME_MASK) != (has_sp->gt & GT_SCHEME_MASK));
	if (failed) { 
		altered = 1;
		res_sp->gt &= ~GT_SCHEME_MASK;
		res_sp->gt |= has_sp->gt & GT_SCHEME_MASK;
	}	/* if */

	if (!(res_sp->gt & GT_SUBSCHEME_MASK)) {
		if (has_sp->gt & GT_SUBSCHEME_MASK) altered = 1;
		res_sp->gt |= has_sp->gt & GT_SUBSCHEME_MASK;
	}	/* if */

	failed |= (has_sp->gt & GT_SUBSCHEME_MASK) &&
	  ((res_sp->gt & GT_SUBSCHEME_MASK) != 
	   (has_sp->gt & GT_SUBSCHEME_MASK));
	if (failed) {
		altered = 1;
		res_sp->gt &= ~GT_SUBSCHEME_MASK;
		res_sp->gt |= has_sp->gt & GT_SUBSCHEME_MASK;
	}	/* if */

	if (!(res_sp->gt & GT_SIZE_MASK)) {
		if (has_sp->gt & GT_SIZE_MASK) altered = 1;
		res_sp->gt |= has_sp->gt & GT_SIZE_MASK;
	}	/* if */

	failed |= (has_sp->gt & GT_SIZE_MASK) &&
	  ((res_sp->gt & GT_SIZE_MASK) != (has_sp->gt & GT_SIZE_MASK));
	if (failed) {
		altered = 1;
		res_sp->gt &= ~GT_SIZE_MASK;
		res_sp->gt |= has_sp->gt & GT_SIZE_MASK;
	}	/* if */

	/* Compare quantity with haslist */
	if (res_p->qty == GGI_AUTO) {
		if (has_p->qty) altered = 1;
		res_p->qty = has_p->qty;
	}	/* if */

	failed |= (has_p->qty != GGI_AUTO) && (res_p->qty != has_p->qty);
	if (failed) {
		altered = 1;
		res_p->qty = has_p->qty;
	}	/* if */

	/* Compare geometry with haslist */
	if (res_p->size.area.x == GGI_AUTO) {
		if (has_p->size.area.x) altered = 1;
		res_p->size.area.x = has_p->size.area.x;
	}	/* if */

	failed |= (has_p->size.area.x != GGI_AUTO) && 
	  (res_p->size.area.x != has_p->size.area.x);
	if (failed) { 
		altered = 1;
		res_p->size.area.x = has_p->size.area.x;
	}	/* if */

	if (res_p->size.area.y == GGI_AUTO) {
		if (has_p->size.area.y) altered = 1;
		res_p->size.area.y = has_p->size.area.y;
	}	/* if */

	failed |= (has_p->size.area.y != GGI_AUTO) &&
	  (res_p->size.area.y != has_p->size.area.y);
	if (failed) {
		altered = 1;
		res_p->size.area.y = has_p->size.area.y;
	}	/* if */

	/* Compare storage type with haslist */
	storage_mask_has = ~(has_p->storage_ok ^ has_p->storage_need);
	if (res_p->storage_ok == GA_STORAGE_DONTCARE) {
		enum ggiGA_storage_type oldok, oldneed;
		
		oldok = res_p->storage_ok;
		oldneed = res_p->storage_need;

		/* Nuance: In has, storage_ok:n = 0, storage_need:n = 1 never 
		 * happens (forbidden combination.)
		 */
		res_p->storage_ok    = has_p->storage_ok;
		res_p->storage_need &= ~storage_mask_has;
		res_p->storage_need |= storage_mask_has & has_p->storage_need;
		res_p->storage_ok   ^= res_p->storage_need & ~storage_mask_has;

		if (oldok != res_p->storage_ok) altered = 1;
		if (oldneed != res_p->storage_need) altered = 1;
	}	/* if */

	storage_mask_res = ~(res_p->storage_ok ^ res_p->storage_need);
	storage_mask = storage_mask_res & storage_mask_has;
	if ((storage_mask & has_p->storage_ok) !=
	    (storage_mask & res_p->storage_ok))
	{
		if (failed) {
			altered = 1;
			res_p->storage_ok   = has_p->storage_ok;
			res_p->storage_need = has_p->storage_need;
		}	/* if */
		failed = 1;
	} else {
		enum ggiGA_storage_type oldok, oldneed;
		
		oldok = res_p->storage_ok;
		oldneed = res_p->storage_need;

		storage_mask = ~storage_mask_res & storage_mask_has;
		res_p->storage_ok   &= ~storage_mask;
		res_p->storage_need &= ~storage_mask;
		res_p->storage_ok   |= storage_mask & has_p->storage_ok;
		res_p->storage_need |= storage_mask & has_p->storage_ok;

		if (oldneed != res_p->storage_need) altered = 1;
		if (oldok != res_p->storage_ok) altered = 1;
	}	/* if-else */

	/* Compare storage snap with haslist. */
	if (res_sp->buf_snap.area.x == GGI_AUTO) {
		if (has_sp->buf_snap.area.x) altered = 1;
		res_sp->buf_snap.area.x = has_sp->buf_snap.area.x;
	}	/* if */

	failed |= (has_sp->buf_snap.area.x != GGI_AUTO) && 
	  (res_sp->buf_snap.area.x != has_sp->buf_snap.area.x);
	if (failed) {
		altered = 1;
		res_sp->buf_snap.area.x = has_sp->buf_snap.area.x;
	}	/* if */

	if (res_sp->buf_snap.area.y == GGI_AUTO) {
		if (has_sp->buf_snap.area.y) altered = 1;
		res_sp->buf_snap.area.y = has_sp->buf_snap.area.y;
	}	/* if */

	failed |= (has_sp->buf_snap.area.y != GGI_AUTO) &&
	  (res_sp->buf_snap.area.y != has_sp->buf_snap.area.y);
	if (failed) {
		altered = 1;
		res_sp->buf_snap.area.y = has_sp->buf_snap.area.y;
	}	/* if */

	if (altered) ggiGAFlagModified(res);
	if (failed) return(altered ? 2 : 4);
	return 0;

 bothcaps:
	fprintf(stderr, "fixme: %s:%s:%d: Cap code needs to be implemented\n",
		DEBUG_INFO);
	return 4;
 rescap:
	fprintf(stderr, "fixme: %s:%s:%d: Cap code needs to be implemented\n",
		DEBUG_INFO);
	return 4;
 hascap:
	fprintf(stderr, "fixme: %s:%s:%d: Cap code needs to be implemented\n",
		DEBUG_INFO);
	return 4;
}	/* ggiGA_default_tank_precheck */


int ggiGA_default_mode_precheck (CALLBACK_ARGS)
{
	/* This can be used by targets to provide alternative resource
	 * trees for modes of different schemes/resolutions.
	 *
	 * Implementation of this can wait until such targets exist.
	 */

	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_mode_precheck */


int ggiGA_default_precheck (CALLBACK_ARGS)
{
	if (ggiGAIsTagHead(res)) {
		fprintf(stderr, "Tag group heads not yet implemented\n");
		return -1;
	}	/* if */

	if (ggiGAIsMotor(res)) {
		return ggiGA_default_motor_precheck(CALLBACK_PASSARGS);
	}	/* if */

	if (ggiGAIsCarb(res)) {
		return ggiGA_default_carb_precheck(CALLBACK_PASSARGS);
	}	/* if */

	if (ggiGA_FULLTYPE(res) == GA_RT_FRAME) {
		return ggiGA_default_mode_precheck(CALLBACK_PASSARGS);
	}	/* if */

	return ggiGA_default_tank_precheck(CALLBACK_PASSARGS);
}	/* ggiGA_default_precheck */


/* The check callback checks whether storage (or other allocatable 
 * quantities) is actually available, and sends back suggestions.
 * It does not actually mark the checked quantity as allocated.
 * We know that any resource that makes it to the check callback
 * has suceeded the precheck callback.
 *
 * The postcheck callback actually marks regions of storage as 
 * used (for the duration of the call to ggiGACheck, at least.)
 *
 * The recheck callback re-marks regions as used after
 * they have been temporarily "unchecked" by the uncheck callback,
 * or if the whole list is being rechecked from the top to
 * roll back to a previous state.  In the former case, the resource
 * will be marked as failed.
 *
 * These three callbacks will often share the same actual callback 
 * function, as they do here.
 *
 * It is known that the resource has passed precheck, and it has
 * passed the do_fit function before these callbacks are called.
 * 
 * NOTE: In-service resources *will* be passed to these callbacks, 
 * so they should be anticipated (and they can be told apart by
 * the GA_STATE_NORESET state flag).
 */
int ggiGA_default_motor_check (CALLBACK_ARGS)
{
	/* For now, we should not be getting any rechecks. */
	LIB_ASSERT (command != GA_CB_RECHECK);

	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);

	return 0;
}	/* ggiGA_default_motor_check */


int ggiGA_default_carb_check(CALLBACK_ARGS)
{
	/* For now, we should not be getting any rechecks. */
	LIB_ASSERT (command != GA_CB_RECHECK);

	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);

	return 0;
}	/* ggiGA_default_carb_check */


int ggiGA_default_tank_check (CALLBACK_ARGS)
{
	/* For now, we should not be getting any rechecks. */
	LIB_ASSERT (command != GA_CB_RECHECK);

	/* Here we will be checking with the storage handlers.
	 * If the resource in in service, we must choose the
	 * same exact storage location as it is using in the
	 * in-service storage state.
	 */

	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);

	if (command != GA_CB_POSTCHECK) return GALLOC_OK;

	/* Here we will be reserving with the storage handlers.
	 * (Not in the actual in-service storage, rather in our
	 * hypothetical storage)
	 */

	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);

	return 0;
}	/* ggiGA_default_tank_check */


int ggiGA_default_check (CALLBACK_ARGS)
{
	if (ggiGAIsTagHead(res)) {
		fprintf(stderr, "fixme: %s:%s:%d: Tag group heads not yet implemented\n",
			DEBUG_INFO);
		return -1;
	}	/* if */

	if (ggiGAIsMotor(res)) {
		return ggiGA_default_motor_check(CALLBACK_PASSARGS);
	}	/* if */

	if (ggiGAIsCarb(res)) {
		return ggiGA_default_carb_check(CALLBACK_PASSARGS);
	}	/* if */

	return ggiGA_default_tank_check(CALLBACK_PASSARGS);
}	/* ggiGA_default_check */


/* The uncheck callback removes any pre-allocation of storage that
 * the given resource caused.  The default is to force a full reset
 * and renegotiation of the previous resources in the request list,
 * so targets should flag and handle this case on their own.  This
 * default behavior is subject to change, so doubly so.
 */
int ggiGA_default_uncheck (CALLBACK_ARGS)
{
	LIB_ASSERT(0 /* You probably don't want default uncheck callback */);

	if (ggiGAIsTagHead(res)) {
		fprintf(stderr, "fixme: %s:%s:%d: Tag group heads not yet implemented\n",
			DEBUG_INFO);
	}	/* if */

	return 3;
}	/* ggiGA_default_uncheck */


/* The set function cements the allocation of resources, and
 * may alter global hardware state (that is, state which affects
 * the basic hardware layout scheme of resources but is not specific
 * to a certain resource.)
 */
int ggiGA_default_motor_set (CALLBACK_ARGS)
{
	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_motor_set */


int ggiGA_default_carb_set(CALLBACK_ARGS)
{
	fprintf(stderr, "fixme: %s:%s:%d: not yet implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_carb_set */


int ggiGA_default_tank_set (CALLBACK_ARGS)
{
	struct ggiGA_resource_props *res_p = NULL;
	struct ggiGA_tank_props *res_sp = NULL;

	/* See if the resource has already been set. */
	if (res->res_state & GA_STATE_NORESET) return 0;

	LIB_ASSERT(!ggiGAIsFailed(res));
	if (ggiGAIsFailed(res)) return 4;
	res_p = res->props;
	if (res_p == NULL) return 4;
	res_sp = &(res_p->sub.tank);

	/* Here we would use the storage managers to reserve storage in the
	 * in-service storage state.  Until then, we will handle RAM resources
	 * by simply allocating them.
	 */
	if (res_p->storage_ok != GA_STORAGE_SWAP) return 4;
	res_sp->read = res_sp->write =
          calloc(res_p->size.area.x * res_p->size.area.y,
		 GT_SIZE(res_sp->gt) / 8);

        if (res_sp->read == NULL) return 2;
	ggiGAFlagModified(res);

	return 0;
}	/* ggiGA_default_tank_set */


int ggiGA_default_set(CALLBACK_ARGS)
{
	if (ggiGAIsTagHead(res)) {
		fprintf(stderr, "fixme: %s:%s:%d: Tag group heads not yet implemented\n",
			DEBUG_INFO);
		return 2;
	}	/* if */
	
	if (ggiGAIsMotor(res)) {
		return ggiGA_default_motor_set(CALLBACK_PASSARGS);
	}	/* if */
	if (ggiGAIsCarb(res)) {
		return ggiGA_default_carb_set(CALLBACK_PASSARGS);
	}	/* if */

	return ggiGA_default_tank_set(CALLBACK_PASSARGS);
}	/* ggiGA_default_set */


/* The unset callback removes any global hardware state.
 */
int ggiGA_default_unset(CALLBACK_ARGS)
{
	fprintf(stderr, "fixme: %s:%s:%d: Default unset not implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_unset */


/* The release callback deallocates storage.
 */
int ggiGA_default_release(CALLBACK_ARGS)
{
	fprintf(stderr, "fixme: %s:%s:%d: Default release not implemented\n",
		DEBUG_INFO);
	return 0;
}	/* ggiGA_default_release */


#if 0

/* ---------------------------------------------------------------------- */
/* New template.							  */
/* ---------------------------------------------------------------------- */

int ggiGARelease_template(ggi_visual_t vis, ggiGA_resource_list *list,
			  ggiGA_resource_handle *handle, 
			  struct ggiGA_template_state *state,
			  void *privstate)
{
	ggiGA_resource_list haslist = NULL;
	ggiGA_resource_list reqlist = NULL;
	ggiGA_resource_list releaselist = NULL;

	ggiGA_resource_handle tmp1 = NULL;
	ggiGA_resource_handle tmp2 = NULL;
	ggiGA_resource_list reslist = NULL;
	int hasDependentResources = 0;

	int rc = GALLOC_OK;


	if (list == NULL) return GGI_EARGINVAL;
	if (handle == NULL) return GGI_EARGINVAL;
	if (handle[0] == NULL) return GALLOC_ESPECIFY;

	reqlist = list[0];
	req = handle[0];

	rc = ggiGAGet(vis, &reslist);
	LIB_ASSERT(rc == GALLOC_OK);

	GALLOCDPRINT("reslist = %p\n", reslist);

	rc = ggiGAFind(reqlist, req);
	if (rc != GALLOC_OK) {
		/* not in this list! */
		rc = GALLOC_EUNAVAILABLE;
		goto err0;
	}	/* if */

	res = ggiGAHandle(reslist, reqlist, req);

	/* We have option of doing more thorough sanity checking here. */
	if (res == NULL) {
		rc = GALLOC_EFAILED;
		goto err0;
	}	/* if */


	/* Make a copy of the haslist, with links back to the master copy. */
	rc = ggiGACopyList(GA_HASLIST(vis), &haslist);
	LIB_ASSERT(rc == GALLOC_OK);
	if (rc != GALLOC_OK) return rc;

	ggiGA_basic_parse_list(haslist);
	reset_haslist(vis, haslist);
	reset_state(vis, state, privstate);

	state->haslist = haslist;

	/* Make a copy of the request, with cleared master links. */
	rc = ggiGACopyList(request, &reqlist);
	LIB_ASSERT(rc == GALLOC_OK);

	if (rc != GALLOC_OK) return rc;
	ggiGA_basic_parse_list(reqlist);
	tmp1 = reqlist;
	while (tmp1 != NULL) {
		tmp1->master = NULL;
		tmp1 = tmp1->next;
	}	/* while */


	/* First check, if there are resources depending on res.
	 * If hasDependenResources is true, releaselist contains the
	 * resource to release plus the ones depending on it.
	 * If false, 'releaselist' is NULL.
	 */
	hasDependentResources = ggiGAGetDependentResources(reslist, res,
							&releaselist);
	if (hasDependentResources) {

		/* Check, if the other resources
		 * can be released, too.
		 * In most cases, it is ok to let motors
		 * and carbs continue to exist w/o the
		 * tank, but not the other way around.
		 */
		if (!ggiGAIsSafe2Release(reslist, res, releaselist)) {
			rc = GALLOC_EFAILED;
			goto err1;
		}	/* if */
	} else {
		ggiGAClone(res, &releaselist);
	}	/* if */

	/* Now release res including all resources depend on it.
	 * state and privstate is needed for the do_callback function.
	 */
	rc = ggiGAReleaseResources(releaselist, state, privstate);
	if (rc != GALLOC_OK) goto err1;
	goto install;


 install:
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGARemoveList(reslist, &releaselist);
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGAEmptyList(&(GA_RESLIST(vis)));
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGACopyList(reslist, &(GA_RESLIST(vis)));
	LIB_ASSERT(rc == GALLOC_OK);
	return rc;

 err1:
	LIB_ASSERT(rc == GALLOC_OK);
	ggiGAEmptyList(&request);
 err0:
	LIB_ASSERT(rc == GALLOC_OK);
	ggiGAEmptyList(&reslist);
	return rc;

}	/* ggiGARelease_template */

#else

/* ---------------------------------------------------------------------- */
/* Old templates, slated for replacement by the above.                    */
/* ---------------------------------------------------------------------- */

int ggiGARelease_template(ggi_visual_t vis, ggiGA_resource_list *list,
			  ggiGA_resource_handle *handle, 
			  struct ggiGA_template_state *state,
			  void *privstate)
{
	ggiGA_resource_list reslist = NULL;
	ggiGA_resource_list reqlist = NULL;
	ggiGA_resource_handle res = NULL;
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

	rc = ggiGAFind(reqlist, req);
	if (rc != GALLOC_OK) {
		/* not in this list! */
		rc = GALLOC_EUNAVAILABLE;
		goto cleanup;
	}	/* if */

	res = ggiGAHandle(reslist, reqlist, req);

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

	/* Caps cannot be freed separately; user must free the one above. */
	if (ggiGAIsCap(res)) goto cleanup;

	/* If we release a compound head, then we release it together
	 * with all attached seeaboves (and CAPs).  We release from the
	 * bottom of the compound upwards.
	 */
	if (ggiGAHasAttachedSeeAboves(reslist, res)) {
		ggiGA_resource_handle resnext = NULL;
		ggiGA_resource_handle tmp = NULL;


		LIB_ASSERT(ggiGAIsCompoundHead(res));

		while (resnext != res) {
			resnext = ggiGAFindLastSeeabove(reslist, res);

			/* All GA_RT_FRAMES are kept, since in order to
			 * change the mode you need to set() anyway.
			 */
			if (ggiGA_TYPE(resnext) == GA_RT_FRAME) goto install;

			tmp = ggiGAHandle(GA_RESLIST(vis),
					  reslist, resnext);

			//rc = release(vis, tmp);
#if 0
			rc = do_callback(vis, reslist, GA_CB_RELEASE,
					tmp, compound, taghead,
					tmp->master, state, privstate);
#endif
			LIB_ASSERT(rc == GALLOC_OK);

			tmp = ggiGAHandle(reqlist, reslist, resnext);
			rc = ggiGARemoveWithCap(&reqlist, &tmp);
			LIB_ASSERT(rc == GALLOC_OK);

			tmp = resnext;
			rc = ggiGARemoveWithCap(&reslist, &tmp);
			LIB_ASSERT(rc == GALLOC_OK);
		}	/* while */

	} else {
		ggiGA_resource_handle tmp;

		/* All GA_RT_FRAMES are kept, since in order to
		 * change the mode you need to set() anyway.
		 */
		if (ggiGA_TYPE(res) == GA_RT_FRAME) goto cleanup;

		tmp = ggiGAHandle(GA_RESLIST(vis), reslist, res);

		// rc = release(vis, tmp);
		LIB_ASSERT(rc == GALLOC_OK);

		rc = ggiGARemoveWithCap(&reslist, &res);
		LIB_ASSERT(rc == GALLOC_OK);

		rc = ggiGARemoveWithCap(&reqlist, &req);
		LIB_ASSERT(rc == GALLOC_OK);
	}	/* if */


 install:
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGAEmptyList(&(GA_RESLIST(vis)));
	LIB_ASSERT(rc == GALLOC_OK);

	rc = ggiGACopyList(reslist, &(GA_RESLIST(vis)));
	LIB_ASSERT(rc == GALLOC_OK);
	return rc;

 cleanup:
	LIB_ASSERT(rc == GALLOC_OK);
	ggiGAEmptyList(&reslist);
	return rc;

}	/* ggiGARelease_template */

#endif
