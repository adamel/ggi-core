/*
******************************************************************************

   LibGAlloc implementation for "stubs" target -- API functions.

   
  
   Copyright (c) Thu Mar 22 2001 by: 
	Brian S. Julin		bri@calyx.com

  
   
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   The above copyright notice applies to all files in this package, unless 
   explicitly stated otherwise in the file itself or in a file named COPYING 
   in the same directory as the file.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.





******************************************************************************
*/


#define COMPILING_GALLOC_STUB_FUNCTIONS
#define COMPILING_GALLOC_C
#include <ggi/internal/galloc.h>
#include <ggi/ga_prop.h>
#include <stdio.h>
#include <string.h>
#include "stubsgalloc.h"


/* _All_ non-local (ie not declared 'static') functions and variables _must_
   be prefixed with the extension name, and for sublibs also with a unique
   sublib identifier. This is to keep the namespace clean on systems where
   all symbols are exported by default.
*/

/*-* API Implementation */


int GALLOC_Stubs_Check_callback(ggi_visual_t vis, ggiGA_resource_handle handle,
				ggiGA_resource_handle compound,
				ggiGA_resource_handle lastmode,
				void **checkstate)
{
  	ggiGA_resource_handle cap = NULL;
	int rc = GALLOC_EUNAVAILABLE;
        int res_state;
	struct stubsgalloc_container_t *checkstate_t = NULL;
	struct ggiGA_mode frame, *frame_p;

        GALLOCDPRINT("%s:%s:%i: called\n", DEBUG_INFO );

	/* This demonstrates how to hold state between callbacks. */
	if (handle == NULL) {
		LIB_ASSERT(compound == NULL);
		LIB_ASSERT(lastmode == NULL);
		if (checkstate[0] == NULL) {
			checkstate[0] = malloc(sizeof(struct stubsgalloc_container_t));
			if (checkstate[0] == NULL) {
				rc = GGI_ENOMEM;
				ggiGAFlagFailed(handle);
				return rc;
			}	/* if */

			checkstate_t = checkstate[0];
			checkstate_t->state = 1;
		} else {
			free(checkstate[0]);
			checkstate[0] = NULL;
		}	/* if */
		return GALLOC_OK;
	}	/* if */

	LIB_ASSERT(compound != NULL);
	LIB_ASSERT(handle != NULL);

	/* We should never be called directly on a cap. */
	LIB_ASSERT(!ggiGAIsCap(handle));

        res_state = (handle->res_state & GA_STATE_REQUEST_MASK);

	/* Resources which are already active have already been checked. */
        if ((res_state & GA_STATE_NORESET) == GA_STATE_NORESET) {
                rc = GALLOC_OK;
                return rc;
        }       /* if */



	/* Temporary cheezy hacks to keep LibBuf working */
	switch (ggiGA_FULLTYPE(handle)) {
	case GA_RT_FRAME:
	  goto frame;
	case GA_RT_BUFFER_ZBUFFER:
	case GA_RT_BUFFER_ABUFFER:
	case GA_RT_RENDERER_DRAWOPS:
	case GA_RT_BOB_DONTCARE:
	  ggiGAFlagSuccess(handle);
	  return GALLOC_OK;
	default:
	  ggiGAFlagFailed(handle);
	  return GALLOC_EUNAVAILABLE;
	}	/* if */

 frame:
	LIB_ASSERT(handle->priv != NULL);

	if (res_state & GA_STATE_NOCHANGE) {

		memcpy(&frame, handle->priv, sizeof(frame));
		rc = ggiCheckMode(vis, &(frame.mode));

		if (rc != GALLOC_OK) {
			ggiGAFlagFailed(handle);
			rc = GALLOC_EFAILED;
		}       /* if */
		return rc;
	}	/* if */

	/* Is there a cap? */
	if (!ggiGAIsCap(handle->next)) {

		/* No cap. */
		rc = ggiCheckMode(vis, ggiGAGetGGIMode(handle));

		if (rc != GALLOC_OK) {
			/* modifications are allowed by ggiCheckMode(),
			 * because GA_STATE_NOCHANGED is NOT set.
			 */
			handle->res_state |= GA_STATE_MODIFIED; 
			rc = GALLOC_OK;
		}       /* if */
		return rc;
	}       /* if */

	/* OK, since we are stubs and we have to work within the LibGGI
	   API functions, we can only hope that the target implements
	   ggiCheckMode correctly, which means it maximizes the mode. */
	cap = handle->next;
	memcpy(&frame, cap->priv, sizeof(frame));
	if (ggiCheckMode(vis, &(frame.mode)) == GGI_OK) {
		/* Lucky us. */ 
		rc = GALLOC_OK;
		goto finish;
	}	/* if */
	/* Now we try again, using the adjusted values that came back from
	   ggiCheckMode. */
	if (ggiCheckMode(vis, &(frame.mode)) == GGI_OK) {
		/* Lucky us. */ 
		rc = GALLOC_OK;
		goto finish;
	}	/* if */
	/* TODO: Now what to try?? */

 finish:

	/* If any of these assertions fail for a target, we should
	   consider doing a better job above. */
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

	if (res_state & GA_STATE_NOCHANGE) return rc;
	memcpy(handle->priv, &frame, sizeof(frame));
	handle->res_state |= GA_STATE_MODIFIED;
	return rc;
}	/* GALLOC_Stubs_Check_callback */



int GALLOC_Stubs_Set_callback(ggi_visual_t vis,
			      ggiGA_resource_handle handle,
			      ggiGA_resource_handle compound,
			      ggiGA_resource_handle lastmode,
			      void **setstate)
{
        int rc = GALLOC_EFAILED;
	struct ggiGA_mode *frame_p;
        int res_state;

	LIB_ASSERT(handle != NULL);

        GALLOCDPRINT("%s:%s:%i: called\n", DEBUG_INFO);

	if (handle == lastmode) {
		if (*setstate == NULL) {
			/* This is the first callback. */
			*setstate = malloc(sizeof(int));
			*((int *)*setstate) = 1;
			/* We set now for targets like xlib. */
		} else {
			/* This is the last callback. */
			free(*setstate);
			*setstate = NULL;
			return GALLOC_OK;
		}	/* if */
	}	/* if */

	/* Temporary hacks to keep LibBuf working */
	switch (ggiGA_FULLTYPE(handle)) {
	case GA_RT_FRAME:
	  if (*setstate != NULL) return GALLOC_OK;
	  break;
	case GA_RT_RENDERER_DRAWOPS:
	  rc = GALLOC_OK;
	  goto skipmode;
	case GA_RT_BUFFER_ZBUFFER:
	case GA_RT_BUFFER_ABUFFER:
	  goto buffer;
	case GA_RT_BOB_DONTCARE:
	  goto bob;
	default:
	  return GALLOC_EUNAVAILABLE;
	}	/* if */

	LIB_ASSERT(handle->priv != NULL);

	LIB_ASSERT(ggiGA_TYPE(handle) == GA_RT_FRAME);

	if (!handle->res_state && GA_STATE_NORESET) {
		frame_p = (struct ggiGA_mode *)handle->priv;

		rc = ggiSetMode(vis, &(frame_p->mode));
	}

 skipmode:

        res_state = (handle->res_state & GA_STATE_REQUEST_MASK);

	/* No sharing in generic stubs yet, but who knows? */
        if (handle->res_count > 0) {
                /* already in use */
                handle->res_count++;
                rc = GALLOC_OK;
                return rc;
        }       /* if */

	if (rc != GALLOC_OK) {
		ggiGAFlagFailed(handle);
		return rc;
	}       /* if */

        if (rc == GALLOC_OK) {
	        /* Increase usage-counter */
                handle->res_count++;
                handle->vis = vis;
		ggiGAFlagActive(handle);

		/* Do we have a cap?   If so, flag it so template doesn't
		   send it back to us. */
		if (ggiGAIsCap(handle->next)) {
			ggiGAFlagActive(handle);
		}	/* if */
        }       /* if */

        return rc;

 buffer: /* Temporary cheezy code */
	if (lastmode == NULL) return GALLOC_EFAILED;
	handle->props->size.area.x = 
	  ((struct ggiGA_mode *)lastmode->priv)->mode.virt.x;
	handle->props->size.area.y = 
	  ((struct ggiGA_mode *)lastmode->priv)->mode.virt.y;
	handle->props->sub.tank.read = 	handle->props->sub.tank.write =
	  calloc(handle->props->size.area.x * handle->props->size.area.y,
		 GT_SIZE(handle->props->sub.tank.gt) / 8);

	if (handle->props->sub.tank.read == NULL) return GALLOC_EUNAVAILABLE;

	rc = GALLOC_OK;
	goto skipmode;

 bob:
	if (ggiGAIsMotor(handle)) {
	  rc = GALLOC_OK;
	  goto skipmode;
	}
	if (ggiGAIsCarb(handle)) {
	  handle->props->sub.carb.block = calloc(sizeof(void *), 1);
	  if (handle->props->sub.carb.block == NULL) 
	    return GALLOC_EUNAVAILABLE;
	  handle->props->sub.carb.block[0] = 
	    calloc(STUBS_GALLOC_BOB_CARB_ROWSIZE, handle->props->qty);
	  if (handle->props->sub.carb.block[0] == NULL) {
	    free (handle->props->sub.carb.block);
	    return GALLOC_EUNAVAILABLE;
	  }
	  handle->props->sub.carb.numblock = 1;
	  rc = GALLOC_OK;
	  goto skipmode;
	}
	handle->props->sub.tank.read = 	handle->props->sub.tank.write =
	  calloc(handle->props->size.area.x * handle->props->size.area.y,
		 GT_SIZE(handle->props->sub.tank.gt) / 8);
	if (handle->props->sub.tank.read == NULL) return GALLOC_EUNAVAILABLE;
	rc = GALLOC_OK;
	goto skipmode;
	
}	/* GALLOC_Stubs_Set_callback */



int GALLOC_Stubs_Release_callback(ggi_visual_t vis, 
				  ggiGA_resource_handle handle)
{
	int rc = GALLOC_EFAILED;

	/* Silence compiler warnings */
	vis = vis;

	GALLOCDPRINT("%s:%s:%i: called\n", DEBUG_INFO );

	LIB_ASSERT(handle != NULL);

	if ((handle->res_state & GA_STATE_FAILED) == GA_STATE_FAILED) {
		/* allocation failed! */
		rc = GALLOC_OK;
		return rc;
	}	/* if */

	handle->res_count--;
	if (handle->res_count < 0) {
		/* Never allocated! */
		handle->res_count = 0;
		rc = GALLOC_OK;
		return rc;
	}	/* if */
	LIB_ASSERT(handle->res_count >= 0);
	printf("%s:%s:%i: handle->res_count: %i\n",
		DEBUG_INFO, handle->res_count);

	if (handle->res_count > 0) {
		/* already in use */
		rc = GALLOC_OK;
		return rc;
	}	/* if */

	/* Temporary cheezy hacks to keep LibBuf working */
	switch (ggiGA_FULLTYPE(handle)) {
	case GA_RT_FRAME:
	case GA_RT_RENDERER_DRAWOPS:
	  return GALLOC_OK;
	case GA_RT_BUFFER_ZBUFFER:
	case GA_RT_BUFFER_ABUFFER:
	  free (handle->props->sub.tank.read);
	  handle->props->sub.tank.read = handle->props->sub.tank.write = NULL;
	  return GALLOC_OK;
	default:
	  return GALLOC_EUNAVAILABLE;
	}	/* if */


	/* The stubs target only knows how to handle GA_RT_FRAME resources.
	   Others should never get here as they are screened by ggiGACheck */
	LIB_ASSERT(ggiGA_TYPE(handle) == GA_RT_FRAME);
	LIB_ASSERT(handle->priv != NULL);

	/* The caller has to use ggiClose() instead.
	 */
	rc = GALLOC_OK;

	return rc;
}	/* GALLOC_Stubs_Release_callback */


int GALLOC_Stubs_Check(ggi_visual_t vis, ggiGA_resource_list request,
		       ggiGA_resource_list *result)
{
	GALLOCDPRINT("GALLOC_Stubs_Check(%p,%p,%p) called\n", 
		     vis, request, result);
	return ggiGACheck_template(vis, request, result, 
				   &GALLOC_Stubs_Check_callback);
}	/* GALLOC_Stubs_Check */


int GALLOC_Stubs_Set(ggi_visual_t vis, ggiGA_resource_list request,
		     ggiGA_resource_list *result)
{
	return ggiGASet_template(vis, request, result, 
				 &GALLOC_Stubs_Set_callback);
}	/* GALLOC_Stubs_Set */


int GALLOC_Stubs_Release(ggi_visual_t vis, ggiGA_resource_list *list,
			 ggiGA_resource_handle *handle)
{
	return ggiGARelease_template(vis, list, handle, 
				     &GALLOC_Stubs_Release_callback);
}	/* GALLOC_Stubs_Release */


int GALLOC_Stubs_CheckIfShareable(ggi_visual *vis,
				  ggiGA_resource_handle handle, 
				  ggiGA_resource_handle tocompare)
{
	/* Silence compiler warnings */
	vis = vis;
	handle = handle;
	tocompare = tocompare;

	return (GALLOC_EFAILED);
}	/* GALLOC_Stubs_CheckIfShareable */


int GALLOC_Stubs_anprintf(ggi_visual *vis, ggiGA_resource_list request, 
			  size_t size, char *format, char **out)
{
	ggiGA_resource_handle ptr;
	char *result, *curr;
	int count;

	/* Silence compailer warnings */
        vis = vis;
	format = format;

	if (size == 0) {
		/* This is a silly request, but for consistency... */
		*out = malloc(1);
		**out = '\0';
		return (0);
	}	/* if */

	if (request == NULL) { /* This resource list is empty. */
		if (size > 13) size = 13;
		result = calloc(size + 1, 1);
		strncpy(result, "<Empty List>\n", size);
		*out = result;
		return (size);
	}	/* if */

	/* This is the lazy person's implementation. */
	curr = result = calloc((size + 1), sizeof(char));
	ptr = request;
	count = 0;
	while(ptr != NULL) {
		int tsize;

		tsize = snprintf(curr, size, 
		  "%s %i) %s %s, %s %i (Handle = %p) Usage: %i\n" 
		  "     State:%s%s%s%s%s%s%s\n",
		  (ptr->res_state & GA_STATE_SEEABOVE) ? "^" : "*",
		  count++, 
		  ggiGAIsMotor(ptr) ? "motor" : 
			(ggiGAIsCarb(ptr) ? "carb" : "tank"),
		  GA_RTSTRING(ptr->res_type),
		  GA_RTSUBSTRING(ptr->res_type),
		  (ptr->res_state & GA_STATE_TAG_MASK), 
		  ptr,
		  ptr->res_count,
		  (ptr->res_state & GA_STATE_NORESET)	? " -resetable"	 : "",
		  (ptr->res_state & GA_STATE_NOCHANGE)	? " -negotiable" : "",
		  (ptr->res_state & GA_STATE_MODIFIED)	? " +modified"	 : "",
		  (ptr->res_state & GA_STATE_FAILED)	? " *failure"	 : "",
		  ggiGAIsShareable(ptr)			? " +shareable"	 : "",
		  (ptr->res_state & GA_STATE_CAP)	? " +cap"	 : "",
		  (ptr->priv == NULL) ? "" : "\n     +Private");

		size -= tsize;   /* we know tsize <= size */
		if (size <= 0) break;
		curr += tsize;

		if ((ptr->props != NULL) && ggiGAIsMotor(ptr)) {
			tsize = snprintf(curr, size, 
					 "     +Props:  Available ROPs: %i\n"
					 "              Positioning Dotgrid: "
					 "corner %i,%i (snap %i,%i), "
					 "size %i,%i (snap %i,%i)\n"
					 "              "
					 "Dot ratio X: Min %i/%i max %i/%i, "
					 "Dot ratio Y: Min %i/%i max %i/%i\n",
					 ptr->props->sub.motor.rops,
					 ptr->props->sub.motor.grid_start.x,
					 ptr->props->sub.motor.grid_start.y,
					 ptr->props->sub.motor.pos_snap.x,
					 ptr->props->sub.motor.pos_snap.y,
					 ptr->props->sub.motor.grid_size.x,
					 ptr->props->sub.motor.grid_size.y,
					 ptr->props->sub.motor.size_snap.x,
					 ptr->props->sub.motor.size_snap.y,
					 ptr->props->sub.motor.mul_min.x,
					 ptr->props->sub.motor.div_max.x,
					 ptr->props->sub.motor.mul_max.x,
					 ptr->props->sub.motor.div_min.x,
					 ptr->props->sub.motor.mul_min.y,
					 ptr->props->sub.motor.div_max.y,
					 ptr->props->sub.motor.mul_max.y,
					 ptr->props->sub.motor.div_min.y
					 );
			
			size -= tsize;   /* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
		}
		if ((ptr->props != NULL) && ggiGAIsCarb(ptr)) {
			tsize = snprintf(curr, size, 
					 "     +Props:  \n"
					 "     %i blocks",
					 ptr->props->sub.carb.numblock
					 );
			size -= tsize;   /* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
		}
		if ((ptr->props != NULL) && ggiGAIsTank(ptr)) {
			tsize = snprintf(curr, size, 
					 "     +Props:  Graphtype %x"
					 " Advanced Buffer Format %p\n"
					 "              Buffer Read: %p Write: %p"
					 " Snap: 2D(%i,%i) or 1D(%i)\n",
					 ptr->props->sub.tank.gt, 
					 ptr->props->sub.tank.db, 
					 ptr->props->sub.tank.read, 
					 ptr->props->sub.tank.write, 
					 ptr->props->sub.tank.buf_snap.area.x, 
					 ptr->props->sub.tank.buf_snap.area.y, 
					 ptr->props->sub.tank.buf_snap.linear
					 );
			
			size -= tsize;   /* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
		}
		if (ptr->props != NULL) {
		  	tsize = snprintf(curr, size, 
					 "        Size: 2D(%i,%i) or 1D(%i)\n"
					 "        Quantity: %i  Flags %x\n",
					 ptr->props->size.area.x, 
					 ptr->props->size.area.y, 
					 ptr->props->size.linear,
					 ptr->props->qty,
					 ptr->props->flags
					 );
			
			size -= tsize;   /* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
			tsize = snprintf(curr, size, 
				"       Need: %s%s%s%s%s%s%s%s%s\n",
			  (ptr->props->storage_need == GA_STORAGE_DONTCARE) ? 
				" +any"   : "",
			  (ptr->props->storage_need & GA_STORAGE_SECONDARY) ? 
				" +secondary"   : "",
			  (ptr->props->storage_need & GA_STORAGE_VIRT) ? 
				" +virtual ram"   : "",
			  (ptr->props->storage_need & GA_STORAGE_RAM) ? 
				" +real ram"   : "",
			  (ptr->props->storage_need & GA_STORAGE_TRANSFER) ? 
				" +accelerated transfer"   : "",
			  (ptr->props->storage_need & GA_STORAGE_DIRECT) ? 
				" +direct access"   : "",
			  (ptr->props->storage_need & GA_STORAGE_VRAM) ? 
				" +onboard"   : "",
			  (ptr->props->storage_need & GA_STORAGE_READONLY) ? 
				" -read"   : "",
			  (ptr->props->storage_share & GA_SHARE_COPYONWRITE) ? 
				" +copy on write"   : ""
					 ); /* snprintf */

			size -= tsize;   /* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
			tsize = snprintf(curr, size, 
				"       OK:   %s%s%s%s%s%s%s%s%s\n",
			  (ptr->storage_ok & GA_STORAGE_SECONDARY) ? 
				" +secondary" : "",
			  (ptr->storage_ok & GA_STORAGE_VIRT) ? 
				" +virtual ram" : "",
			  (ptr->storage_ok & GA_STORAGE_RAM) ? 
				" +real ram" : "",
			  (ptr->storage_ok & GA_STORAGE_TRANSFER) ? 
				" +accelerated transfer" : "",
			  (ptr->storage_ok & GA_STORAGE_DIRECT) ? 
				" +direct access" : "",
			  (ptr->storage_ok & GA_STORAGE_VRAM) ? 
				" +onboard" : "",
			  (ptr->storage_ok & GA_STORAGE_READONLY) ? 
				" -read" : "",
			  (ptr->storage_share & GA_SHARE_COPYONWRITE) ? 
				" +copy on write" : "",
			  (ptr->storage_share & GA_SHARE_SHARED) ?
				" +shared" : ""
					 ); /* snprintf */

			size -= tsize;	/* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
		}	/* if */
		if ((ptr->res_type == GA_RT_FRAME) &&
		    (ptr->priv != NULL))
		{
			tsize = snprintf(curr, size,"     +Mode: ");
			size -= tsize;	/* we know tsize <= size */
			if (size <= 0) break;
			curr += tsize;
			if (size > 128) {
			/* Dangerous... 128 is just a guess */
				ggiSPrintMode(curr,
					&(((struct ggiGA_mode *)
					(ptr->priv))->mode));
				tsize = strlen(curr);
				curr += tsize;
				size -= tsize;
				snprintf(curr, 2, "\n");
				curr++;
				size--;
			}	/* if */
			else break;
		}	/* if */
		ptr = ptr->next;
	}	/* while */

	*out = result;
	return (strlen(result));
}	/* GALLOC_Stubs_anprintf */


int GALLOC_Stubs__Mode(ggi_visual *vis, ggiGA_resource_handle *out)
{
	GALLOCDPRINT("Function GALLOC_Stubs__Mode (%p, %p) called.\n", 
		     vis, out);

	/* Silence compiler warnings */
	vis = vis;

	LIB_ASSERT(out != NULL); /* People who call this should know better. */

	if (out[0] == NULL) {
		/* Create new resource and make GGI_AUTO */
		ggi_mode *tmp;

		out[0] = calloc(1, sizeof(struct ggiGA_resource));
		if (out[0] == NULL) goto err0;

		out[0]->priv = calloc(1, sizeof(struct ggiGA_mode));
		if (out[0]->priv == NULL) goto err1;

		out[0]->priv_size = sizeof(struct ggiGA_mode);
		tmp = &(((struct ggiGA_mode *)(out[0]->priv))->mode);
		tmp->frames    = GGI_AUTO;
		tmp->visible.x = GGI_AUTO;
		tmp->visible.y = GGI_AUTO;
		tmp->virt.x    = tmp->virt.y = GGI_AUTO;
		tmp->size.x    = tmp->size.y = GGI_AUTO;
		tmp->graphtype = GGI_AUTO;
		tmp->dpp.x     = tmp->dpp.y = GGI_AUTO;
	}	/* if */

	out[0]->res_type = GA_RT_FRAME;
	/* Set up db. */
	return(GALLOC_OK);
 err1:
	free(out[0]);
	out[0] = NULL;
 err0:
	return(GALLOC_EUNAVAILABLE);
}	/* Galloc_Stubs__Mode */
