/*
******************************************************************************

   Galloc implementation for X target - bob functions.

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



int check_bob(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle compound,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
	ggiGA_resource_handle cap = NULL;
	ggi_xwin_common *priv = NULL;
	struct GA_x_bob *bob = NULL;

	int rc = GALLOC_EUNAVAILABLE;
	int res_state;

	int width, height, depth;
	int maxwidth, maxheight, maxdepth;


	LIB_ASSERT(handle != NULL);

	priv = LIBGGI_PRIVATE(vis);

	res_state = (handle->res_state & GA_STATE_REQUEST_MASK);


	if (handle->priv == NULL) {
		LIB_ASSERT(sizeof(struct GA_x_bob) > 0);
		bob = calloc(1, sizeof(struct GA_x_bob));
		if (!bob) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */

		handle->priv = (void *)bob;
		handle->priv_size = sizeof(struct GA_x_bob);
	} else {
		bob = (struct GA_x_bob *)handle->priv;
	}	/* if */

	LIB_ASSERT(bob != NULL);
	LIB_ASSERT(bob->bobimage == NULL);


	if ((res_state != GA_STORAGE_VIRT)
	   && (res_state != GA_STORAGE_DONTCARE)) {
		rc = GALLOC_EFAILED;
		goto err0;
	}	/* if */


#warning do checking here using the 2D range manager!

	width = handle->props->size.area.x;
	height = handle->props->size.area.y;
	depth = handle->props->sub.tank.gt;

	if (lastmode != NULL) {
		struct ggiGA_mode *ga_mode = NULL;

		ga_mode = (struct ggiGA_mode *)lastmode->priv;

		maxwidth = ga_mode->mode.visible.x;
		maxheight = ga_mode->mode.visible.y;
		maxdepth = sizeof(ggi_pixel);
#if 0
		/* This is Xlib */
		maxdepth = ga_mode->mode.graphtype;
#endif
		LIB_ASSERT((maxwidth * maxheight * maxdepth) > 0);
	} else {
		/* maxsize */
		maxwidth = priv->defsize.x;
		maxheight = priv->defsize.y;
		maxdepth = sizeof(ggi_pixel);
#if 0
		/* This is Xlib */
		maxdepth = priv->visual.depth;
#endif
		LIB_ASSERT((maxwidth * maxheight * maxdepth) > 0);
	}	/* if */


	if (width == GGI_AUTO) handle->props->size.area.x = width = maxwidth;
	if (height == GGI_AUTO) handle->props->size.area.y = height = maxheight;
	if (depth == GGI_AUTO) handle->props->sub.tank.gt = depth = maxdepth;

	if ((width > maxwidth) || (height > maxheight) || (depth > maxdepth)) {
		if (res_state & GA_STATE_NOCHANGE) {
			rc = GALLOC_EFAILED;
			goto err0;
		} else {
			rc = GALLOC_OK;
			handle->res_state |= GA_STATE_MODIFIED;
		}	/* if */
	}	/* if */

	if (width > maxwidth) width = maxwidth;
	if (height > maxheight) height = maxheight;
	if (depth != maxdepth) depth = maxdepth;
#if 0
	/* This is Xlib */
	if (depth > maxdepth) depth = maxdepth;
#endif

	LIB_ASSERT((width * height * depth) > 0);

	/* Test */
	bob->bobimage = malloc(width * height * depth);
#if 0
	/* This is Xlib */
	bob->bobimage = malloc(width * height * GT_SIZE(depth));
#endif
	if (!bob->bobimage) {
		rc = GALLOC_EFAILED;
		goto err0;
	}	/* if */

	free(bob->bobimage);
	bob->bobimage = NULL;
	rc = GALLOC_OK;


	LIB_ASSERT((width * height * depth) > 0);

	handle->res_state |= GA_STATE_MODIFIED;
	handle->props->size.area.x = width;
	handle->props->size.area.y = height;
	handle->props->sub.tank.gt = depth;



	/* Is there a cap? */
	if (!ggiGAIsCAP(handle->next)) {

		/* No cap. */

		/* Already handled */
		goto exit;
	}	/* if */


	cap = handle->next;

#warning Make sure, the coords are in pixels here

	width = cap->props->size.area.x;
	height = cap->props->size.area.y;
	depth = cap->props->sub.tank.gt;


	/* Handle GGI_AUTO */
	if (lastmode != NULL) {
		struct ggiGA_mode *ga_mode = NULL;

		ga_mode = (struct ggiGA_mode *)lastmode->priv;

		maxwidth = ga_mode->mode.visible.x;
		maxheight = ga_mode->mode.visible.y;
		maxdepth = sizeof(ggi_pixel);
#if 0
		/* This is Xlib */
		maxdepth = ga_mode->mode.graphtype;
#endif
		LIB_ASSERT((maxwidth * maxheight * maxdepth) > 0);
	} else {
		/* maxsize */
		maxwidth = priv->defsize.x;
		maxheight = priv->defsize.y;
		maxdepth = sizeof(ggi_pixel);
#if 0
		/* This is Xlib */
		maxdepth = priv->visual.depth;
#endif
		LIB_ASSERT((maxwidth * maxheight * maxdepth) > 0);
	}	/* if */



	if (width == GGI_AUTO) handle->props->size.area.x = width = maxwidth;
	if (height == GGI_AUTO) handle->props->size.area.y = height = maxheight;
	if (depth == GGI_AUTO) handle->props->sub.tank.gt = depth = maxdepth;

	if ((width > maxwidth) || (height > maxheight) || (depth > maxdepth)) {
		if (res_state & GA_STATE_NOCHANGE) {
			rc = GALLOC_EFAILED;
			goto err0;
		} else {
			rc = GALLOC_OK;
			handle->res_state |= GA_STATE_MODIFIED;
		}	/* if */
	}	/* if */

	if (width > maxwidth) width = maxwidth;
	if (height > maxheight) height = maxheight;
	if (depth != maxdepth) depth = maxdepth;
#if 0
	/* This is Xlib */
	if (depth > maxdepth) depth = maxdepth;
#endif

	LIB_ASSERT((width * height * depth) > 0);

	/* Test */
	bob->bobimage = malloc(width * height * depth);
#if 0
	/* This is Xlib */
	bob->bobimage = malloc(width * height * GT_SIZE(depth));
#endif
	if (!bob->bobimage) {
		rc = GALLOC_EFAILED;
		goto err0;
	}	/* if */

	free(bob->bobimage);
	bob->bobimage = NULL;
	rc = GALLOC_OK;

	handle->res_state |= GA_STATE_MODIFIED;
	handle->props->size.area.x = width;
	handle->props->size.area.y = height;
	handle->props->sub.tank.gt = depth;


exit:
	handle->storage_ok = GA_STORAGE_VIRT;
	LIB_ASSERT(handle->priv != NULL);
	rc = GALLOC_OK;
	return rc;

err0:
	handle->res_state |= GA_STATE_FAILED;
	return rc;
}	/* check_bob */



int set_bob(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
	ggi_xwin_common *priv = NULL;
	struct GA_x_bob *bob = NULL;
	int rc = GALLOC_EFAILED;

	int width, height, depth;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(handle->priv != NULL);


	priv = LIBGGI_PRIVATE(vis);

	if (handle->priv == NULL) {
		goto err0;
	}	/* if */

	width = handle->props->size.area.x;
	height = handle->props->size.area.y;
	depth = handle->props->sub.tank.gt;

	LIB_ASSERT((width * height * depth) > 0);

	printf("%s:%s:%i: width (%i), height (%i), depth (%i, %i)\n",
		DEBUG_INFO, width, height, depth, GT_SIZE(depth));

	bob = (struct GA_x_bob *)handle->priv;
	LIB_ASSERT(bob != NULL);

	bob->bobimage = calloc(1, width * height * depth);
	if (!bob->bobimage) goto err0;

	printf("%s:%s:%i: bob %p, bobimage %p\n",
		DEBUG_INFO, bob, bob->bobimage);

#if 0
	/* This belongs into Xlib!! */
	bobaddr = calloc(1, (width * height *
			 GT_SIZE(handle->props->sub.tank.gt) + 7)
			 / 8);
	if (!bobaddr) goto err0;

	bob->bobimage = XCreateImage(priv->x.display,
				  priv->visual.visual,
				  priv->visual.depth,
				  ZPixmap,	/* format */
				  0,		/* offset */
				  bobaddr,	/* data */
				  width, height,	/* size */
				  8,		/* bitmap_pad */
				  0);		/* bytes_per_line */
#ifdef GGI_LITTLE_ENDIAN
	bob->bobimage->byte_order = LSBFirst;
	bob->bobimage->bitmap_bit_order = LSBFirst;
#else
	bob->bobimage->byte_order = MSBFirst;
	bob->bobimage->bitmap_bit_order = MSBFirst;
#endif

#endif


	rc = GALLOC_OK;


	if (rc != GALLOC_OK) {
		goto err1;
	}	/* if */

	return rc;

err1:
	free(bob->bobimage);
	free(bob);
	handle->priv_size = 0;
	handle->priv = NULL;
err0:
	rc = GALLOC_EFAILED;
	handle->res_state |= GA_STATE_FAILED;
	return rc;
}	/* set_bob */



int release_bob(ggi_visual_t vis, ggiGA_resource_handle handle)
{
	struct GA_x_bob *bob = NULL;
	int rc = GALLOC_OK;

	LIB_ASSERT(handle != NULL);

	if (handle->priv == NULL) {
		/* never allocated */
		rc = GALLOC_OK;
		goto exit;
	}	/* if */

	bob = (struct GA_x_bob *)handle->priv;

	free(bob->bobimage);
	free(bob);
	handle->priv_size = 0;
	handle->priv = NULL;

exit:
	return rc;
}	/* release_bob */
