/*
******************************************************************************

   Galloc implementation for X target - window functions.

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

#include "xgalloc.h"



int check_window(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle compound,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
        struct GA_x_window *window = NULL;
	int rc = GALLOC_EUNAVAILABLE;

	int res_state;

	LIB_ASSERT(handle != NULL);


	res_state = (handle->res_state & GA_STATE_REQUEST_MASK);

	switch (handle->res_type & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_WINDOW_DONTCARE & GA_RT_SUBTYPE_MASK):

		/* Oops! Don't know, what to do here. So fail!
		 */
		rc = GALLOC_ESPECIFY;
		handle->res_state |= GA_STATE_FAILED;
		break;

	case (GA_RT_WINDOW_YUV & GA_RT_SUBTYPE_MASK):

		/* not implemented yet */
		rc = GALLOC_EUNAVAILABLE;
		handle->res_state |= GA_STATE_FAILED;
		break;

	case (GA_RT_WINDOW_MM & GA_RT_SUBTYPE_MASK):
		{
	        ggi_visual_t subvis;
	        ggi_mode mode;


		if (handle->priv == NULL) {
			window = calloc(1, sizeof(struct GA_x_window));
			if (!window) {
				rc = GGI_ENOMEM;
				handle->res_state |= GA_STATE_FAILED;
				goto win_mm_err;
			}	/* if */

			handle->priv = (void *)window;
			handle->priv_size = sizeof(struct GA_x_window);
		} else {
			window = (struct GA_x_window *)handle->priv;
		}	/* if */

		LIB_ASSERT(window != NULL);

		if (lastmode != NULL) {
			struct ggiGA_mode *ga_mode = NULL;

			ga_mode = (struct ggiGA_mode *)lastmode->priv;
			memcpy(&mode, &(ga_mode->mode), sizeof(ggi_mode));
		} else {
			ggiGetMode(vis, &mode);
		}	/* if */

		subvis = ggiOpen("display-sub", vis, NULL);
		if (!subvis) {
			rc = GALLOC_EUNAVAILABLE;
			handle->res_state = GA_STATE_FAILED;
			goto err0;
		}	/* if */

#warning Make sure the coords are in pixels here
		/* top left corner */
		mode.visible.x = handle->props->sub.motor.grid_start.x;
		mode.visible.y = handle->props->sub.motor.grid_start.y;

		/* width/heigth */
		mode.virt.x = handle->props->size.area.x;
		mode.virt.y = handle->props->size.area.y;

		rc = ggiCheckMode(subvis, &mode);

		if ((res_state & GA_STATE_NOCHANGE) == GA_STATE_NOCHANGE) {
			rc = GALLOC_EFAILED;
			handle->res_state |= GA_STATE_FAILED;
			goto win_mm_err;
		} else {
			rc = GALLOC_OK;
			handle->res_state |= GA_STATE_MODIFIED;
		}	/* if */

		if (window->vis != NULL) ggiClose(window->vis);
		window->vis = subvis;
		memcpy(&(window->mode), &mode, sizeof(ggi_mode));

		rc = GALLOC_OK;
		break;

win_mm_err:
		ggiClose(subvis);
		break;
		}

	}	/* switch */

	return rc;

err0:
	return rc;
}	/* check_window */



int set_window(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
	struct GA_x_window *window;
	int rc = GALLOC_EFAILED;

	LIB_ASSERT(handle != NULL);

	if (handle->priv == NULL) {
		/* not allocated before */
		rc = GALLOC_EFAILED;
		handle->res_state |= GA_STATE_FAILED;
		goto err0;
	}	/* if */


	switch (handle->res_type & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_WINDOW_DONTCARE & GA_RT_SUBTYPE_MASK):

		/* Oops! Don't know, what to do here. So fail!
		 */
		rc = GALLOC_EUNAVAILABLE;
		handle->res_state |= GA_STATE_FAILED;
		break;

	case (GA_RT_WINDOW_YUV & GA_RT_SUBTYPE_MASK):

		/* not implemented yet */
		rc = GALLOC_EUNAVAILABLE;
		handle->res_state |= GA_STATE_FAILED;
		break;

	case (GA_RT_WINDOW_MM & GA_RT_SUBTYPE_MASK):
		window = (struct GA_x_window *)handle->priv;

		rc = ggiSetMode(window->vis, &(window->mode));
		LIB_ASSERT(rc == GALLOC_OK);

		if (rc != GALLOC_OK) {
			rc = GALLOC_EFAILED;
			handle->res_state = GA_STATE_FAILED;
			goto win_mm_err;
		}       /* if */

		break;

win_mm_err:
		ggiClose(window->vis);
		free(window);
		handle->priv_size = 0;
		handle->priv = NULL;
		break;

	}	/* switch */

err0:
	return rc;
}	/* set_window */



int release_window(ggi_visual_t vis, ggiGA_resource_handle handle)
{
	struct GA_x_window *window;
	int rc = GALLOC_OK;

	LIB_ASSERT(handle != NULL);

	if (handle->priv == NULL) {
		/* never allocated */
		rc = GALLOC_OK;
		goto exit;
	}	/* if */


	switch (handle->res_type & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_WINDOW_DONTCARE & GA_RT_SUBTYPE_MASK):

		/* Oops! Don't know, what to do here. So fail!
		 */
		rc = GALLOC_EUNAVAILABLE;
		handle->res_state |= GA_STATE_FAILED;
		break;

	case (GA_RT_WINDOW_YUV & GA_RT_SUBTYPE_MASK):

		/* Not implemented yet! */
		rc = GALLOC_EUNAVAILABLE;
		handle->res_state |= GA_STATE_FAILED;
		break;

	case (GA_RT_WINDOW_MM & GA_RT_SUBTYPE_MASK):
		window = (struct GA_x_window *)handle->priv;

		ggiClose(window->vis);
		free(window);
		handle->priv_size = 0;
		handle->priv = NULL;

		rc = GALLOC_OK;
		break;

	}	/* switch */


exit:
	return rc;
}	/* release_window */
