/*
******************************************************************************

   Galloc implementation for X target - buffer functions.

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

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#include <stdio.h>

#include "xgalloc.h"



int check_buffer(ggi_visual_t vis,
		 ggiGA_resource_handle handle,
		 ggiGA_resource_handle compound,
		 ggiGA_resource_handle previous,
		 ggiGA_resource_handle lastmode)
{
	ggi_xwin_common *priv = NULL;
	struct GA_x_buffer *buffer = NULL;
	ggi_mode mode;
	size_t buf_size;
	int w,h,depth;

	int dbnum;
	int storage_need;

	int rc = GALLOC_EUNAVAILABLE;



	LIB_ASSERT(handle != NULL);
	priv = LIBGGI_PRIVATE(vis);

	storage_need = handle->props->storage_need & GA_STORAGE_NEED_MASK;

	if (lastmode != NULL) {
		struct ggiGA_mode *ga_mode;

		ga_mode = ((struct ggiGA_mode *)lastmode->priv);
		memcpy(&mode, &ga_mode->mode, sizeof(ggi_mode));
	} else {
		ggiGetMode(vis, &mode);
	}	/* if */

	if (handle->props->size.area.x == GGI_AUTO)
		handle->props->size.area.x = mode.visible.x;
	if (handle->props->size.area.y == GGI_AUTO)
		handle->props->size.area.y = mode.visible.y;
	if (handle->props->sub.tank.gt == GGI_AUTO)
		handle->props->sub.tank.gt = mode.graphtype;

#warning You have to convert the dots/max_div into pixels here

	w = handle->props->size.area.x;
	h = handle->props->size.area.y;
	depth = GT_SIZE(handle->props->sub.tank.gt);

	buf_size = w * h * depth;

	if (buf_size <= 0) {
		/* either user error or overflow bug */
		goto fail;
	}	/* if */


	switch (handle->res_type & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_BUFFER_DONTCARE & GA_RT_SUBTYPE_MASK):

	case (GA_RT_BUFFER_RAW & GA_RT_SUBTYPE_MASK):

	/* X seems to handle all buffer-types as raw-buffers.
	 * That's good as we don't have to care about them.
	 */
	case (GA_RT_BUFFER_ZBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_ABUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_SBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_TBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_LSTEREO & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_RSTEREO & GA_RT_SUBTYPE_MASK):

		if (handle->priv == NULL) {
			buffer = malloc(sizeof(struct GA_x_buffer));
			if (!buffer) {
				/* not enough memory available */
				goto fail_dontcare;
			}	/* if */
			handle->priv = (void *)buffer;
			handle->priv_size = sizeof(struct GA_x_buffer);
		} else {
			buffer = (struct GA_x_buffer *)handle->priv;
		}	/* if */

		LIB_ASSERT(buffer != NULL);

		if ( (storage_need == GA_STORAGE_DONTCARE)
		  || (storage_need & GA_STORAGE_TRANSFER)
		  || (storage_need & GA_STORAGE_DIRECT)
		  || (storage_need & GA_STORAGE_VRAM) )
		{
			dbnum = ggiDBGetNumBuffers(vis);
			if (dbnum == 0) {
				/* no directbuffer available */
				if (storage_need == GA_STORAGE_DONTCARE) {
					goto try_dontcare_ram;
				}	/* if */

				goto fail_dontcare;
			}	/* if */

			rc = GALLOC_OK;
			handle->res_state |= GA_STATE_SHAREABLE;
			handle->storage_ok =
				(GA_STORAGE_TRANSFER | GA_STORAGE_DIRECT | GA_STORAGE_VRAM);
			goto exit;
		}	/* if */


try_dontcare_ram:
		if ( (storage_need == GA_STORAGE_DONTCARE)
		  || (storage_need & GA_STORAGE_VIRT)
		  || (storage_need & GA_STORAGE_RAM) )
		{
			buffer->buf = malloc(buf_size);
			if (!buffer->buf) {
				/* not enough memory available */
				if (storage_need == GA_STORAGE_DONTCARE) {
					free(buffer->buf);
					buffer->buf = NULL;
					goto try_dontcare_secondary;
				}	/* if */

				goto fail_dontcare;
			}	/* if */

			free(buffer->buf);
			buffer->buf = NULL;

			rc = GALLOC_OK;
			handle->res_state |= GA_STATE_SHAREABLE;
			handle->storage_ok =
				(GA_STORAGE_VIRT | GA_STORAGE_RAM);
			goto exit;
		}	/* if */


try_dontcare_secondary:
		if ( (storage_need & GA_STORAGE_DONTCARE)
		  || (storage_need & GA_STORAGE_SECONDARY) )
		{
#if 0
			int fd;

#warning Should we emulate MMIO-access by using mmap() or should we use a filedescriptor directly?

			if (!buffer->filename) goto fail_dontcare;

			fd = open(buffer->filename,
					O_CREAT | O_TRUNC | O_RDWR, 0600);
			if (fd < 0) goto fail_dontcare;

			close(fd);

			rc = GALLOC_OK;
			handle->storage_ok = GA_STORAGE_SECONDARY;
			goto exit;
#else
			goto fail;
#endif
		}	/* if */



fail_dontcare:
		printf("buffer-check -- point FAIL_DONTCARE\n");
		goto fail;


	case (GA_RT_BUFFER_SWATCH & GA_RT_SUBTYPE_MASK):

		/* not implemented yet */
		goto fail;

	}	/* switch */

exit:
	return rc;

fail:
	rc = GALLOC_EUNAVAILABLE;
	handle->res_state |= GA_STATE_FAILED;
	return rc;
}	/* check_buffer */



int set_buffer(ggi_visual_t vis,
		ggiGA_resource_handle handle,
		ggiGA_resource_handle previous,
		ggiGA_resource_handle lastmode)
{
	ggi_xwin_common *priv;
	struct GA_x_buffer *buffer;

	int rc = GALLOC_EUNAVAILABLE;

	int dbnum;
	int storage_ok;

	LIB_ASSERT(handle != NULL);
	priv = LIBGGI_PRIVATE(vis);

	buffer = (struct GA_x_buffer *)handle->priv;

	storage_ok = handle->storage_ok & GA_STORAGE_OK_MASK;


	switch (handle->res_type & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_BUFFER_DONTCARE & GA_RT_SUBTYPE_MASK):

	case (GA_RT_BUFFER_RAW & GA_RT_SUBTYPE_MASK):

	/* X seems to handle all buffer-types as raw-buffers.
	 * That's good as we don't have to care about them.
	 */
	case (GA_RT_BUFFER_ZBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_ABUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_SBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_TBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_LSTEREO & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_RSTEREO & GA_RT_SUBTYPE_MASK):

		if ( (storage_ok & GA_STORAGE_TRANSFER)
		  || (storage_ok & GA_STORAGE_DIRECT)
		  || (storage_ok & GA_STORAGE_VRAM) )
		{
			int actype;

			dbnum = ggiDBGetNumBuffers(vis);
			if (dbnum == 0) {
				goto fail_dontcare;
			}	/* if */

			buffer->db = ggiDBGetBuffer(vis, dbnum);

			if (!(buffer->db->type & GGI_DB_SIMPLE_PLB)) {
				goto fail_dontcare;
			}	/* if */

			if (handle->props->storage_need & GA_STORAGE_READONLY) {
				actype = GGI_ACTYPE_READ;
			} else {
				actype = (GGI_ACTYPE_READ | GGI_ACTYPE_WRITE);
			}	/* if */

			rc = ggiResourceAcquire(buffer->db->resource, actype);
			LIB_ASSERT(rc == GALLOC_OK);
			if (rc != GALLOC_OK) {
				goto fail_dontcare;
			}	/* if */

			buffer->buf = NULL;
			buffer->buf_size = 0;
			buffer->read = buffer->db->read;
			buffer->write = buffer->db->write;

			rc = GALLOC_OK;
			goto exit;
		}	/* if */


		if ( (storage_ok & GA_STORAGE_VIRT)
		  || (storage_ok & GA_STORAGE_RAM) )
		{
			size_t size;

			size = handle->props->size.area.x *
				handle->props->size.area.y *
				GT_SIZE(handle->props->sub.tank.gt);

			buffer->buf = malloc(size);
			if (!buffer->buf) {
				goto fail_dontcare;
			}	/* if */

			buffer->buf_size = size;
			buffer->read = buffer->buf;
			buffer->write = buffer->buf;

			rc = GALLOC_OK;
			goto exit;
		}	/* if */


		if ( (storage_ok & GA_STORAGE_DONTCARE)
		  || (storage_ok & GA_STORAGE_SECONDARY) )
		{
#if 0
			int fd;
			int prot, flags;
			int filesize;

			if (!buffer->filename) goto fail_dontcare;
			fd = open(buffer->filename,
					O_CREAT | O_TRUNC | O_RDWR, 0600);
			if (fd < 0) goto fail_dontcare;


			flags = MAP_FIXED | MAP_PRIVATE;
			prot = PROT_READ;
			if (!(storage_ok & GA_STORAGE_READONLY)) {
				prot |= PROT_WRITE;
			}	/* if */

#warning Set the filesize here

			buffer->buf = mmap(0, filesize, prot, flags, fd, 0);

			close(fd);

			if (buffer->buf == MAP_FAILED) {
				buffer->buf = NULL;
				goto fail_dontcare;
			}	/* if */

			rc = GALLOC_OK;
			goto exit;
#else
			goto fail;
#endif
		}	/* if */



fail_dontcare:
		printf("buffer-check -- point FAIL_DONTCARE\n");
		goto fail;


	case (GA_RT_BUFFER_SWATCH & GA_RT_SUBTYPE_MASK):

		/* not implemented yet */
		goto fail;


	}	/* switch */

exit:
	return rc;

fail:
	rc = GALLOC_EUNAVAILABLE;
	handle->res_state |= GA_STATE_FAILED;
	return rc;
}	/* set_buffer */



int release_buffer(ggi_visual_t vis, ggiGA_resource_handle handle)
{
	ggi_xwin_common *priv;
	struct GA_x_buffer *buffer;

	int rc = GALLOC_OK;

	int storage_ok;

	LIB_ASSERT(handle != NULL);
	priv = LIBGGI_PRIVATE(handle->vis);

	buffer = (struct GA_x_buffer *)handle->priv;
	storage_ok = handle->storage_ok & GA_STORAGE_OK_MASK;


	switch (handle->res_type & GA_RT_SUBTYPE_MASK) {
	case (GA_RT_BUFFER_DONTCARE & GA_RT_SUBTYPE_MASK):

	case (GA_RT_BUFFER_RAW & GA_RT_SUBTYPE_MASK):

	/* X seems to handle all buffer-types as raw-buffers.
	 * That's good as we don't have to care about them.
	 */
	case (GA_RT_BUFFER_ZBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_ABUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_SBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_TBUFFER & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_LSTEREO & GA_RT_SUBTYPE_MASK):
	case (GA_RT_BUFFER_RSTEREO & GA_RT_SUBTYPE_MASK):

		if ( (storage_ok & GA_STORAGE_TRANSFER)
		  || (storage_ok & GA_STORAGE_DIRECT)
		  || (storage_ok & GA_STORAGE_VRAM) )
		{
			if (buffer->db == NULL) {
				/* never allocated */
				rc = GALLOC_OK;
				goto exit;
			}	/* if */

			rc = ggiResourceRelease(buffer->db->resource);
			LIB_ASSERT(rc == GALLOC_OK);

			buffer->db = NULL;
			buffer->read = NULL;
			buffer->write = NULL;

			rc = GALLOC_OK;
			goto exit;
		}	/* if */


		if ( (storage_ok & GA_STORAGE_VIRT)
		  || (storage_ok & GA_STORAGE_RAM) )
		{
			LIB_ASSERT(buffer->buf != NULL);

			free(buffer->buf);

			buffer->buf = NULL;
			buffer->buf_size = 0;
			buffer->read = NULL;
			buffer->write = NULL;

			rc = GALLOC_OK;
			goto exit;
		}	/* if */


		if ( (storage_ok & GA_STORAGE_DONTCARE)
		  || (storage_ok & GA_STORAGE_SECONDARY) )
		{
			LIB_ASSERT(buffer->buf != NULL);

			rc = munmap(buffer->buf, buffer->buf_size);
			if (rc < 0) {
				goto fail_dontcare;
			}	/* if */

			rc = GALLOC_OK;
			goto exit;
		}	/* if */

fail_dontcare:
		goto fail;


	case (GA_RT_BUFFER_SWATCH & GA_RT_SUBTYPE_MASK):

		/* not implemented yet */
		goto fail;


	}	/* switch */

exit:
	return rc;

fail:
	rc = GALLOC_EFAILED;
	handle->res_state |= GA_STATE_FAILED;
	return rc;
}	/* release_buffer */
