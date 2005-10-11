/* $Id$
******************************************************************************

   LibGAlloc implementation for "X" target -- API functions.

   
  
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


#include <ggi/internal/galloc.h>
#include <ggi/ga_prop.h>
#include <stdio.h>
#include <string.h>
#include "xgalloc.h"


/* _All_ non-local (ie not declared 'static') functions and variables _must_
   be prefixed with the extension name, and for sublibs also with a unique
   sublib identifier. This is to keep the namespace clean on systems where
   all symbols are exported by default.
*/

/*-* API Implementation */

int GALLOC_X_Check(ggi_visual_t vis, ggiGA_resource_list request,
		   ggiGA_resource_list *result)
{
	struct ggiGA_template_state state;
	struct galloc_x_state privstate;
	int rc;

	memset(&privstate, 0, sizeof(struct galloc_x_state));
	state.haslist = NULL;

	RESLIST_FOREACH(state.mode, request) {
		if (state.mode->res_type == GA_RT_FRAME &&
		   (state.mode->res_state & (GA_STATE_CAP | GA_STATE_NORESET))
		    == GA_STATE_NORESET)
			break;
	}
	if (state.mode) {
		memcpy(&privstate.minmode, state.mode->priv, sizeof(ggi_mode));
		memcpy(&privstate.maxmode, state.mode->priv, sizeof(ggi_mode));
	}
	/* If no mode active, this gets best available mode. */
	ggiCheckMode(vis, &privstate.maxmode);

	rc = ggiGACheck_template(vis, request, result, &state, &privstate);
	ggiGADestroyList(&(state.haslist));
	return rc;
}	/* GALLOC_X_Check */


int GALLOC_X_Set(ggi_visual_t vis, ggiGA_resource_list request,
		     ggiGA_resource_list *result)
{
	struct ggiGA_template_state state;
	struct galloc_x_state privstate;
	int rc;

	memset(&privstate, 0, sizeof(struct galloc_x_state));
	state.haslist = NULL;
	RESLIST_FOREACH(state.mode, request) {
		if (state.mode->res_type == GA_RT_FRAME &&
		   (state.mode->res_state & (GA_STATE_CAP | GA_STATE_NORESET))
		    == GA_STATE_NORESET)
			break;
	}
	if (state.mode) {
		memcpy(&privstate.minmode, state.mode->priv, sizeof(ggi_mode));
		memcpy(&privstate.maxmode, state.mode->priv, sizeof(ggi_mode));
	}

	/* If no mode active, this gets best available mode. */
	ggiCheckMode(vis, &privstate.maxmode);

	rc = ggiGASet_template(vis, request, result, &state, NULL);
	ggiGADestroyList(&(state.haslist));
	return rc;
}	/* GALLOC_X_Set */


int GALLOC_X_Release(ggi_visual_t vis, ggiGA_resource_list *list,
			 ggiGA_resource_handle *handle)
{
	struct ggiGA_template_state state;
	return ggiGARelease_template(vis, list, handle, &state, NULL);
}	/* GALLOC_X_Release */


int GALLOC_X_CheckIfShareable(ggi_visual *vis,
			      ggiGA_resource_handle handle, 
			      ggiGA_resource_handle tocompare)
{
	/* Silence compiler warnings */
	vis = vis;
	handle = handle;
	tocompare = tocompare;

	return (GALLOC_EFAILED);
}	/* GALLOC_X_CheckIfShareable */


/* Lots of the following should go into templates.c or other core files. */

/* Used to look up index of a pointer in the list, for more
 * human readable view of the inter-resource relationships.  
 * If found, a string with the index of the resource in the
 * list is returned, else a string containing the pointer value
 * is returned. 
 */
static int idx_str(char *buf, int size, ggiGA_resource_list list, 
		   ggiGA_resource_handle cthis) {
	int i;
	ggiGA_resource_handle tmp;

	if (ggiGAFind(list, cthis)) {
		return snprintf(buf, size, "<%p>", (void *)cthis);
	}	/* if */

	i = 0;
	RESLIST_FOREACH(tmp, list) {
		i++;
		if (tmp == cthis) break;
	}
	return snprintf(buf, size, "(%d)", i);
}

/* Generates a string for the common attributes of a resource, minus the 
 * inter-resource relationships.
 */
static int common_str(char *buf, int size, ggiGA_resource_handle res,
		      ggi_visual_t vis)
{
	enum ggiGA_resource_state s;

	s = res->res_state;
	return snprintf(buf, size, " %6s %s, %s "
			"Usage: %i (Handle = %p)\n"
			"     State:%s%s%s%s%s%s\n",
			ggiGAIsMotor(res) ? "motor" : 
			(ggiGAIsCarb(res) ? "carb" : "tank"),
			GA_RTSTRING(vis, res->res_type),
			GA_RTSUBSTRING(vis, res->res_type),
			res->res_count,
			(void *)res,
			(s & GA_STATE_NORESET)	? " -resetable"	 : "",
			(s & GA_STATE_NOCHANGE)	? " -negotiable" : "",
			(s & GA_STATE_MODIFIED)	? " +modified"	 : "",
			(s & GA_STATE_FAILED)	? " !failure"	 : "",
			ggiGAIsShareable(res)	? " +shareable"	 : "",
			(s & GA_STATE_CAP)	? " +cap"	 : "");
}

static int storage_str(char *buf, int size, enum ggiGA_storage_type st)
{
	return snprintf(buf, size, "%s%s%s%s%s%s%s%s%s%s%s",
			(st == GA_STORAGE_DONTCARE)	? " +any"	: "",
			(st & GA_STORAGE_SECONDARY)	? " +secondary"	: "",
			(st & GA_STORAGE_TERTIARY)	? " +tertiary"	: "",
			(st & GA_STORAGE_VIRT)		? " +virtual"	: "",
			(st & GA_STORAGE_RAM)		? " +ram"	: "",
			(st & GA_STORAGE_TRANSFER)	? " +transfer"	: "",
			(st & GA_STORAGE_HOTPIPE)	? " +hotpipe"	: "",
			(st & GA_STORAGE_DIRECT)	? " +direct"	: "",
			(st & GA_STORAGE_ONBOARD)	? " +onboard"   : "",
			((st & GA_STORAGE_WRITE) || 
			 (!st == GA_STORAGE_DONTCARE))	? ""   : " -write",
			(st & GA_STORAGE_READ) || 
			 (!st == GA_STORAGE_DONTCARE)   ? ""	: " -read");
}

static int motor_str(char *buf, int size, struct ggiGA_resource_props *props)
{
	struct ggiGA_motor_props *m;
	m = &(props->sub.motor);
	return snprintf(buf, size, 
			"     +Props:  Available ROPs: %i\n"
			"              Positioning Dotgrid: "
			"corner %i,%i (snap %i,%i), "
			"size %i,%i (snap %i,%i)\n"
			"              "
			"Dot ratio X: Min %i/%i max %i/%i, "
			"Dot ratio Y: Min %i/%i max %i/%i\n",
			m->rops,
			m->grid_start.x, m->grid_start.y,
			m->pos_snap.x, m->pos_snap.y,
			m->grid_size.x, m->grid_size.y,
			m->size_snap.x, m->size_snap.y,
			m->mul_min.x, m->div_max.x,
			m->mul_max.x, m->div_min.x,
			m->mul_min.y, m->div_max.y,
			m->mul_max.y, m->div_min.y
			);
}

static int carb_str(char *buf, int size, struct ggiGA_resource_props *props)
{
	struct ggiGA_carb_props *c;
	c = &(props->sub.carb);
	return snprintf(buf, size, 
			"     +Props:  \n"
			"     %i blocks",
			c->numblock
			);
}

static int tank_str(char *buf, int size, struct ggiGA_resource_props *props)
{
	struct ggiGA_tank_props *t;
	t = &(props->sub.tank);
	return snprintf(buf, size, 
			"     +Props:  Graphtype %x"
			" Advanced Buffer Format %p\n"
			"              Buffer Read: %p Write: %p"
			" Snap: 2D(%i,%i) or 1D(%i)\n",
			t->gt, (void *)t->db, 
			t->read, t->write, 
			t->buf_snap.area.x, t->buf_snap.area.y, 
			t->buf_snap.linear
			);
}

int GALLOC_X_anprintf(ggi_visual *vis, ggiGA_resource_list request, 
			  size_t size, const char *format, char **out)
{
	ggiGA_resource_handle ptr;
	char *result, *curr;
	int count;

	/* Silence compiler warnings */
        vis = vis;
	format = format;

	if (size == 0) {
		/* This is a silly request, but for consistency... */
		*out = malloc((size_t)1);
		**out = '\0';
		return (0);
	}	/* if */

	if (request == NULL || RESLIST_EMPTY(request)) {
		/* This resource list is empty. */
		if (request == NULL) {
			if (size > 17) size = 17;
			result = calloc(size + 1, sizeof(char));
			strncpy(result, "<No list header>\n", size);
		} else {
			if (size > 13) size = 13;
			result = calloc(size + 1, sizeof(char));
			strncpy(result, "<Empty List>\n", size);
		}
		*out = result;
		return (size);
	}	/* if */

	/* This is the lazy person's implementation. */
	curr = result = calloc((size + 1), sizeof(char));
	count = 0;

	RESLIST_FOREACH(ptr, request) {
		int tsize;

#define POST_SNPRINTF \
		size -= tsize;   /* we know tsize <= size */ \
		if (size <= 0) break;			     \
		curr += tsize

		if (ptr->res_state & GA_STATE_SEEABOVE) {
			tsize = snprintf(curr, size, "^ %3i)", count++);
		} else {
			tsize = snprintf(curr, size, "* %3i)", count++);
		}
		POST_SNPRINTF;

		tsize = common_str(curr, size, ptr, vis);
		POST_SNPRINTF;

		tsize = snprintf(curr, size, "     TAG: %i",
				 ptr->res_state & GA_STATE_TAG_MASK);
		POST_SNPRINTF;

		if (ptr->master != NULL) {
			tsize = snprintf(curr, size, " master: %p",
					 (void *)ptr->master);
			POST_SNPRINTF;
		}
		if (ptr->left != NULL) {
			tsize = snprintf(curr, size, " left: ");
			POST_SNPRINTF;
			tsize = idx_str(curr, size, request, ptr->left);
			POST_SNPRINTF;
		}
		if (ptr->right != NULL) {
			tsize = snprintf(curr, size, " right: ");
			POST_SNPRINTF;
			tsize = idx_str(curr, size, request, ptr->right);
			POST_SNPRINTF;
		}
		tsize = snprintf(curr, size, "\n");
		POST_SNPRINTF;

		if ((ptr->props != NULL) && ggiGAIsMotor(ptr)) {
			tsize = motor_str(curr, size, ptr->props);
			POST_SNPRINTF;
		}
		if ((ptr->props != NULL) && ggiGAIsCarb(ptr)) {
			tsize = carb_str(curr, size, ptr->props);
			POST_SNPRINTF;
		}
		if ((ptr->props != NULL) && ggiGAIsTank(ptr)) {
			tsize = tank_str(curr, size, ptr->props);
			POST_SNPRINTF;
		}
		if (ptr->props != NULL) {
		  	tsize = snprintf(curr, size, 
					 "        Size: 2D(%i,%i) or 1D(%i)\n"
					 "        Quantity: %i  Flags %x\n"
					 "       Need:",
					 ptr->props->size.area.x, 
					 ptr->props->size.area.y, 
					 ptr->props->size.linear,
					 ptr->props->qty,
					 ptr->props->flags
					 );
			POST_SNPRINTF;
			tsize = storage_str(curr, size, 
					    ptr->props->storage_need);
 			POST_SNPRINTF;

			tsize = snprintf(curr, size, "\n       OK:   ");
			POST_SNPRINTF;
			tsize = storage_str(curr, size,
					    ptr->props->storage_ok);
 			POST_SNPRINTF;
			tsize = snprintf(curr, size, "\n");
 			POST_SNPRINTF;
		}	/* if */
		if (ptr->priv != NULL)	{
			tsize = snprintf(curr, size, 
					 "     +Private (size %lu)\n", 
					 (unsigned long int)ptr->priv_size);
			POST_SNPRINTF;
		}
		if ((ptr->res_type == GA_RT_FRAME) &&
		    (ptr->priv != NULL))
		{
			tsize = snprintf(curr, size,"     +Mode: ");
			POST_SNPRINTF;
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
	}	/* foreach */

	*out = result;
	return (strlen(result));
}	/* GALLOC_X_anprintf */


int GALLOC_X__Mode(ggi_visual *vis, ggiGA_resource_handle *out)
{
	DPRINT("Function GALLOC_X__Mode (%p, %p) called.\n", 
		vis, out);

	/* Silence compiler warnings */
	vis = vis;

	/* People who call this should know better. */
	LIB_ASSERT(out != NULL, "out == NULL");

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
}	/* Galloc_X__Mode */
