/*
******************************************************************************

   Galloc implementation for X target - frame functions.

   Copyright (C) 2001	Christoph Egger	[Christoph_Egger@t-online.de]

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

#include <stdio.h>
#include <string.h>

#include "xgalloc.h"



int check_frame(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle compound,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
	ggiGA_resource_handle cap = NULL;
	int rc = GALLOC_EFAILED;
	struct ggiGA_mode frame;
	struct ggiGA_mode *frame_p = NULL;

	int res_state;

	res_state = (handle->res_state & GA_STATE_REQUEST_MASK);


	LIB_ASSERT(handle->priv != NULL);
	LIB_ASSERT(handle->props == NULL);
	frame_p = (struct ggiGA_mode *)handle->priv;

	LIB_ASSERT(frame_p != NULL);

	if (res_state & GA_STATE_NOCHANGE) {
		memcpy(&frame, frame_p, sizeof(struct ggiGA_mode));
		rc = ggiCheckMode(vis, &(frame.mode));

		if (rc != GGI_OK) {
			handle->res_state |= GA_STATE_FAILED;
			rc = GALLOC_EFAILED;
			goto err0;
		}	/* if */

		goto exit;
	}	/* if */

	/* Is there a cap? */
	if (!ggiGAIsCAP(handle->next)) {
		rc = ggiCheckMode(vis, &(frame_p->mode));

		if (rc != GGI_OK) {
			/* modifications are allowed by
			 * ggiCheckMode(), because
			 * GA_STATE_NOCHANGED is NOT set.
			 */
			handle->res_state |= GA_STATE_MODIFIED;
			rc = GALLOC_OK;
		}	/* if */

		goto exit;
	}	/* if */

	cap = handle->next;
	memcpy(&frame, cap->priv, sizeof(struct ggiGA_mode));
	if (ggiCheckMode(vis, &(frame.mode)) == GGI_OK) {
		/* Lucky us. */
		rc = GALLOC_OK;
		goto finish;
	}	/* if */

	/* Now we try again, using the adjusted values that
	 * came back from ggiCheckMode.
	 */
	if (ggiCheckMode(vis, &(frame.mode)) == GGI_OK) {
		/* Lucky us. */
		rc = GALLOC_OK;
		goto finish;
	}	/* if */

	/* TODO: Now what to try?? */

finish:
	/* If any of these assertions fail for a target, we should
	 * consider doing a better job above.
	 */
	frame_p = (struct ggiGA_mode *)cap->priv;

	LIB_ASSERT(frame.mode.visible.x <= frame_p->mode.visible.x ||
		   frame_p->mode.visible.x == GGI_AUTO);
	LIB_ASSERT(frame.mode.visible.y <= frame_p->mode.visible.y ||
		   frame_p->mode.visible.y == GGI_AUTO);
	LIB_ASSERT(frame.mode.virt.x <= frame_p->mode.virt.x ||
		   frame_p->mode.virt.x == GGI_AUTO);
	LIB_ASSERT(frame.mode.virt.y <= frame_p->mode.virt.y ||
		   frame_p->mode.virt.y == GGI_AUTO);
	LIB_ASSERT(GT_DEPTH(frame.mode.graphtype) <=
		   GT_DEPTH(frame_p->mode.graphtype) ||
		   frame_p->mode.graphtype == GT_AUTO);

	frame_p = (struct ggiGA_mode *)handle->priv;
	LIB_ASSERT(frame.mode.visible.x >= frame_p->mode.visible.x ||
		   frame_p->mode.visible.x == GGI_AUTO);
	LIB_ASSERT(frame.mode.visible.y >= frame_p->mode.visible.y ||
		   frame_p->mode.visible.y == GGI_AUTO);
	LIB_ASSERT(frame.mode.virt.x >= frame_p->mode.virt.x ||
		   frame_p->mode.virt.x == GGI_AUTO);
	LIB_ASSERT(frame.mode.virt.y >= frame_p->mode.virt.y ||
		   frame_p->mode.virt.y == GGI_AUTO);
	LIB_ASSERT(GT_DEPTH(frame.mode.graphtype) >=
		   GT_DEPTH(frame_p->mode.graphtype) ||
		   frame_p->mode.graphtype == GT_AUTO);

	memcpy(handle->priv, &frame, sizeof(frame));
	handle->res_state |= GA_STATE_MODIFIED;


exit:
	LIB_ASSERT(handle->priv != NULL);
	rc = GALLOC_OK;
	return rc;

err0:
	handle->res_state &= ~GA_STATE_MODIFIED;
	handle->res_state |= GA_STATE_FAILED;
	LIB_ASSERT(handle->priv != NULL);

	return rc;
}	/* check_frame */



int set_frame(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
	struct ggiGA_mode *frame;
	int rc = GALLOC_EFAILED;


	frame = (struct ggiGA_mode *)handle->priv;

	rc = ggiSetMode(vis, &(frame->mode));
	if (rc != GALLOC_OK) {
		handle->res_state |= GA_STATE_FAILED;
		rc = GALLOC_EFAILED;
		goto exit;
	}	/* if */
	rc = GALLOC_OK;

exit:
	return rc;
}	/* set_frame */



int release_frame(ggi_visual_t vis, ggiGA_resource_handle handle)
{
	/* nothing todo here!
	 * The caller has to use ggiClose() instead.
	 */

	return GALLOC_OK;
}	/* release_frame */
