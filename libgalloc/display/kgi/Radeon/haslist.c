/*
******************************************************************************

   LibGAlloc implementation for KGI Radeon target -- 
   				Master resource list and associated callbacks
  
   Copyright (c) 2002 Brian S. Julin		[bri@tull.umassp.edu]
   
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

#include "kgi_Radeon_galloc.h"
#include <string.h>

static struct ggiGA_resource_props drawcarb_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_REALRAM,
  sub: {
    carb: {
      can: {
	rop:	LL_ROP_ALPHA_AUX | LL_ROP_Z,
	math:   0xffffffff,  /* All math functions supported. */
	adj:    0
      },
      must: {
	rop:    LL_ROP_AUX,     /* side-buffers only */
	math:   0,           /* No math is mandatory. */
	adj:    0
      }
    }
  }
};

static struct ggiGA_resource drawcarb_res = {
  res_type:	GA_RT_RENDERER_DRAWOPS | GA_RT_CARB,
  res_state:	GA_STATE_SEEABOVE | 1,
  next: NULL,
  props: &drawcarb_props,
};

static struct ggiGA_resource_props hwzbuf_props = {
  storage_ok:   GA_STORAGE_VRAM,
  storage_need: GA_STORAGE_VRAM,
};

static struct ggiGA_resource hwzbuf_res = {
  res_type: GA_RT_BUFFER_ZBUFFER,
  res_state: GA_STATE_SEEABOVE,
  next: &drawcarb_res,
  props: &hwzbuf_props,
  cbflags1: GA_CB_CHECK | GA_CB_RECHECK | GA_CB_POSTCHECK,
  cb1: &kgi_Radeon_galloc_check_hwz,
  cbflags2: GA_CB_SET,
  cb2: &kgi_Radeon_galloc_set_hwz
};

static struct ggiGA_resource_props swzbuf_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_REALRAM,
};

static struct ggiGA_resource swzbuf_res = {
  res_type: GA_RT_BUFFER_ZBUFFER,
  res_state: GA_STATE_SEEABOVE,
  next: &hwzbuf_res,
  props: &swzbuf_props,
  cbflags1: GA_CB_CHECK | GA_CB_RECHECK | GA_CB_POSTCHECK,
  cb1: &kgi_Radeon_galloc_check_cladbuf
};

static struct ggiGA_resource_props swalpha_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_REALRAM,
};

static struct ggiGA_resource swalpha_res = {
  res_type: GA_RT_BUFFER_ABUFFER,
  res_state: GA_STATE_SEEABOVE,
  next: &swzbuf_res,
  props: &swalpha_props,
  cbflags1: GA_CB_CHECK | GA_CB_RECHECK | GA_CB_POSTCHECK,
  cb1: &kgi_Radeon_galloc_check_cladbuf
};

static struct ggiGA_mode frame_priv = {
  mode: {
    frames:	GGI_AUTO,
    visible:	{ GGI_AUTO, GGI_AUTO },
    virt:	{ GGI_AUTO, GGI_AUTO },
    size:	{ GGI_AUTO, GGI_AUTO },
    graphtype:	GT_AUTO,
    dpp:	{ GGI_AUTO, GGI_AUTO },
  },
};

static struct ggiGA_resource frame_res = {
  res_type: GA_RT_FRAME,
  priv: &frame_priv,
  priv_size: sizeof(struct ggiGA_mode),
  next: &swalpha_res,
  cbflags1: GA_CB_PRECHECK | GA_CB_CHECK | GA_CB_UNCHECK | GA_CB_RECHECK,
  cb1: kgi_Radeon_galloc_check_mode,
  cbflags2: GA_CB_SET | GA_CB_UNSET | GA_CB_RELEASE,
  cb2: kgi_Radeon_galloc_set_mode
};

static struct ggiGA_resource_props drawops_motor_props = {
  sub: {
    motor: {	/* No scaling/pixeldoubling supported. */
      mul_min: {1, 1},
      mul_max: {1, 1},
      div_min: {1, 1},
      div_max: {1, 1},
    }
  },
};

static struct ggiGA_resource drawops_motor_res = {
  res_type: GA_RT_RENDERER_DRAWOPS | GA_RT_MOTOR,
  res_state: 1,		/* Tag group 1 */
  next: &frame_res,
  props: &drawops_motor_props
};

ggiGA_resource_list kgi_Radeon_haslist = &drawops_motor_res;


/******************************** callbacks *********************************/

int kgi_Radeon_galloc_check_mode (ggi_visual_t vis,
				  ggiGA_resource_list reslist,
				  enum ggiGA_callback_command command,
				  ggiGA_resource_handle res,
				  ggiGA_resource_handle head,
				  ggiGA_taghead_t taghead,
				  ggiGA_resource_handle has,
				  struct ggiGA_template_state *state,
				  void *privstate) {
	ggi_mode mode;
	kgi_size_t	fb_vram;
	int rc;
	struct kgi_radeon_galloc_container_t *pstate;

	GALLOCDPRINT("kgi_radeon_galloc_check_mode reslist callback called\n");
	
	pstate = privstate;

	/* TODO: even if active process storage on POSTCHECK */
	if (res->res_state & GA_STATE_NORESET) return GALLOC_OK;

	if (command == GA_CB_PRECHECK) {
	  /* TODO: basic comparison of res vs. has including caps. */
	  return GALLOC_OK;
	}

	if (command == GA_CB_POSTCHECK ||
	    command == GA_CB_UNCHECK ||
	    command == GA_CB_RECHECK) goto dostorage;

	/* If we have a cap, try it first */
	if (!ggiGAIsCap(res->next)) goto nocap;

	memcpy(&mode, ggiGAGetGGIMode(res->next), sizeof(ggi_mode));
	rc = ggiCheckMode(vis, &mode);

        /* Now we try again, using the adjusted values that came 
	 * back from ggiCheckMode. 
	 */
        if (rc != GALLOC_OK) rc = ggiCheckMode(vis, &mode);

	if (rc == GALLOC_OK) {
		ggi_mode *minmode;
		/* The cap succeeded.  But did it get a mode above the 
		 * minimum requirements in res?
		 */
		minmode = ggiGAGetGGIMode(res);
		rc |= (minmode->visible.x > mode.visible.x);
		rc |= (minmode->visible.y > mode.visible.y);
		rc |= (minmode->virt.x > mode.virt.x);
		rc |= (minmode->virt.y > mode.virt.y);
		rc |= (GT_DEPTH(minmode->graphtype) > 
		       GT_DEPTH(mode.graphtype));
		rc |= (GT_SCHEME(minmode->graphtype) != 
		       GT_SCHEME(mode.graphtype));
		if (rc != GALLOC_OK) rc = GALLOC_EFAILED;
                return rc;
        }       /* if */

	if (rc == GALLOC_OK) goto done;

 nocap:
	/* cap failed, so let's try the original resource. */
	memcpy(&mode, ggiGAGetGGIMode(res), sizeof(ggi_mode));
        rc = ggiCheckMode(vis, &mode);

	if (rc == GALLOC_OK) {
		res->res_state |= GA_STATE_MODIFIED;
		memcpy(ggiGAGetGGIMode(res), &mode, sizeof(ggi_mode));
		if (!ggiGAIsCap(res->next)) return rc;
		res->next->res_state |= GA_STATE_MODIFIED;
		memcpy(ggiGAGetGGIMode(res->next), &mode, sizeof(ggi_mode));
		return rc;
	}
	
        /* Now we try again, using the adjusted values that came 
	 * back from ggiCheckMode. 
	 */
	rc = ggiCheckMode(vis, &mode);
	if (rc != GALLOC_OK) {
		mode.visible.x = GGI_AUTO;
		mode.visible.y = GGI_AUTO;
		mode.virt.x = GGI_AUTO;
		mode.virt.y = GGI_AUTO;
		mode.graphtype = GT_AUTO;
		rc = ggiCheckMode(vis, &mode);
	}

	if (rc == GALLOC_OK) {
		ggi_mode *minmode, *maxmode;

		/* We got something to succeed -- question is, what? */
		minmode = ggiGAGetGGIMode(res);
		rc |= (minmode->visible.x > mode.visible.x);
		rc |= (minmode->visible.y > mode.visible.y);
		rc |= (minmode->virt.x > mode.virt.x);
		rc |= (minmode->virt.y > mode.virt.y);
		rc |= (GT_DEPTH(minmode->graphtype) > 
		       GT_DEPTH(mode.graphtype));
		rc |= (GT_SCHEME(minmode->graphtype) != 
		       GT_SCHEME(mode.graphtype));

		if (!ggiGAIsCap(res->next)) goto done;
		maxmode = ggiGAGetGGIMode(res->next);
		rc |= (maxmode->visible.x < mode.visible.x);
		rc |= (maxmode->visible.y < mode.visible.y);
		rc |= (maxmode->virt.x < mode.virt.x);
		rc |= (maxmode->virt.y < mode.virt.y);
		rc |= (GT_DEPTH(maxmode->graphtype) <
		       GT_DEPTH(mode.graphtype));
	}

 done:	  
	res->res_state |= GA_STATE_MODIFIED;
	memcpy(ggiGAGetGGIMode(res), &mode, sizeof(ggi_mode));
	if (!ggiGAIsCap(res->next)) return rc;
	res->next->res_state |= GA_STATE_MODIFIED;
	memcpy(ggiGAGetGGIMode(res->next), &mode, sizeof(ggi_mode));
	return rc;

 dostorage:
	
	memcpy(&mode, ggiGAGetGGIMode(res), sizeof(ggi_mode));
#warning assure no hostile app multiply overflow possible here.
	fb_vram = mode.virt.x * mode.virt.y * 
	  (GT_SIZE(mode.graphtype) / 8) * mode.frames;
	if (command == GA_CB_POSTCHECK) goto postcheck;
	if (command == GA_CB_UNCHECK)	goto uncheck;
	if (command == GA_CB_RECHECK)	goto recheck;

 postcheck:
	GALLOCDPRINT("Marking %i bytes of VRAM for framebuffer.\n", fb_vram);
	if (pstate->vram_available < pstate->vram_used + fb_vram) return 1;
	pstate->vram_used += fb_vram;
	return GALLOC_OK;
	
 uncheck:
	GALLOCDPRINT("Unmarking %i bytes of VRAM.\n", fb_vram);
	pstate->vram_used -= fb_vram;
	return 2;

 recheck:
	GALLOCDPRINT("Re-marking %i bytes of VRAM.\n", fb_vram);
	pstate->vram_used += fb_vram;
	return GALLOC_OK;

}


int kgi_Radeon_galloc_set_mode (ggi_visual_t vis,
				ggiGA_resource_list reslist,
				enum ggiGA_callback_command command,
				ggiGA_resource_handle res,
				ggiGA_resource_handle head,
				ggiGA_taghead_t taghead,
				ggiGA_resource_handle has,
				struct ggiGA_template_state *state,
				void *privstate) {
	ggi_mode mode;
	kgi_size_t fb_vram;
	struct kgi_radeon_galloc_container_t *pstate;

	fprintf(stderr, "kgi_Radeon_galloc_set_mode called\n");
	fprintf(stderr, "res_state = %x\n", res->res_state);

	pstate = privstate;

	if (command == GA_CB_UNSET ||
	    command == GA_CB_RELEASE) {
	  fprintf(stderr, "Implement UNSET/RELEASE!!\n");
	  return -1;
	}

	memcpy(&mode, ggiGAGetGGIMode(res), sizeof(ggi_mode));
	/* We assume prior checks prevent multiply overflow here. */
	fb_vram = mode.virt.x * mode.virt.y * 
	  (GT_SIZE(mode.graphtype) / 8) * mode.frames;
	pstate->vram_used += fb_vram;

	if (!(res->res_state & GA_STATE_NORESET))
		return ggiSetMode(vis, ggiGAGetGGIMode(res));
	return GALLOC_OK;	/* Already set, nothing to do. */
}	/* kgi_Radeon_galloc_set_mode */


/* Check for buffers that clad the visual -- they match the 
 * main mode, which is always their compound head right now, until
 * we start supporting floaters.
 */
int kgi_Radeon_galloc_check_cladbuf (ggi_visual_t vis,
				ggiGA_resource_list reslist,
				enum ggiGA_callback_command command,
				ggiGA_resource_handle res,
				ggiGA_resource_handle head,
				ggiGA_taghead_t taghead,
				ggiGA_resource_handle has,
				struct ggiGA_template_state *state,
				void *privstate) {

        struct ggiGA_resource_props *res_p;
	ggi_mode *mode;

	/* We probably don't even need these asserts, remove later. */
	LIB_ASSERT(ggiGA_TYPE(head) == GA_RT_FRAME);
	LIB_ASSERT(head->priv != NULL);

	/* For now, we should not be getting any rechecks. */
        LIB_ASSERT (command != GA_CB_RECHECK);

	/* Storage type checks were handled by precheck */

	if (res == head) {
		fprintf(stderr, "No support for floaters yet.\n");
		goto fail;
	}

        res_p = res->props;

        mode = ggiGAGetGGIMode(head);

	if ((res_p->size.area.x != GGI_AUTO) &&
	    (res_p->size.area.x != mode->virt.x)) goto fail;
	if ((res_p->size.area.y != GGI_AUTO) &&
	    (res_p->size.area.y != mode->virt.y)) goto fail;

	res_p->size.area.x = mode->virt.x;
	res_p->size.area.y = mode->virt.y;

	if (command != GA_CB_POSTCHECK) goto nomark;

	/* Here we would use the storage manager */

 nomark:
	return GALLOC_OK;
 fail:
	return GALLOC_EFAILED;
}

/* Check hardware Z buffer resource.
 */
int kgi_Radeon_galloc_check_hwz (ggi_visual_t vis,
				 ggiGA_resource_list reslist,
				 enum ggiGA_callback_command command,
				 ggiGA_resource_handle res,
				 ggiGA_resource_handle head,
				 ggiGA_taghead_t taghead,
				 ggiGA_resource_handle has,
				 struct ggiGA_template_state *state,
				 void *privstate) {

	kgi_size_t	zbuf_vram;
        struct ggiGA_resource_props *res_p;
	ggi_mode *mode;
	struct kgi_radeon_galloc_container_t *pstate;

	GALLOCDPRINT("kgi_radeon_galloc_check_hwz reslist callback called\n");
	
	pstate = privstate;

	/* We probably don't even need these asserts, remove later. */
	LIB_ASSERT(ggiGA_TYPE(head) == GA_RT_FRAME);
	LIB_ASSERT(head->priv != NULL);

	/* For now, we should not be getting any rechecks. */
        LIB_ASSERT (command != GA_CB_RECHECK);

	/* Storage type checks were handled by precheck */

	if (res == head) {
		fprintf(stderr, "No support for floaters yet.\n");
		goto fail;
	}

        res_p = res->props;

        mode = ggiGAGetGGIMode(head);

	if ((res_p->size.area.x != GGI_AUTO) &&
	    (res_p->size.area.x != mode->virt.x)) goto fail;
	if ((res_p->size.area.y != GGI_AUTO) &&
	    (res_p->size.area.y != mode->virt.y)) goto fail;

	res_p->size.area.x = mode->virt.x;
	res_p->size.area.y = mode->virt.y;

	/* 16-bit Z support only for this whack at it. */
	if (GT_SIZE(res_p->sub.tank.gt) != 16) goto fail;

	if (command != GA_CB_POSTCHECK) goto nomark;

#warning assure no hostile app multiply overflow possible here.
	zbuf_vram = 
	  mode->virt.x * mode->virt.y * (GT_SIZE(res_p->sub.tank.gt)/8);
	/* Add enough padding to ensure we can align it. */
	zbuf_vram += 16;
	GALLOCDPRINT("Marking %i bytes of VRAM for Z buffer.\n", zbuf_vram);
	if (pstate->vram_available < pstate->vram_used + zbuf_vram) return 1;
	pstate->vram_used += zbuf_vram;

 nomark:
	return GALLOC_OK;
 fail:
	return GALLOC_EFAILED;
}

/* We need to calculate the address of the Z buffer. */
int kgi_Radeon_galloc_set_hwz(ggi_visual_t vis,
			      ggiGA_resource_list reslist,
			      enum ggiGA_callback_command command,
			      ggiGA_resource_handle res,
			      ggiGA_resource_handle head,
			      ggiGA_taghead_t taghead,
			      ggiGA_resource_handle has,
			      struct ggiGA_template_state *state,
			      void *privstate) {
	ggi_mode *mode;
	kgi_size_t zbuf_align, zbuf_vram;
	ggi_kgi_priv *kpriv;
	struct kgi_radeon_galloc_container_t *pstate;

	kpriv = LIBGGI_PRIVATE(vis);
	pstate = privstate;

	/* Here we assume that kpriv->fb is well aligned.  
	   Safe assumption though */
	zbuf_align = 16 - pstate->vram_used % 16;
	res->props->sub.tank.read = res->props->sub.tank.write = 
	  kpriv->fb + pstate->vram_used + zbuf_align;

	/* TODO: make sure this is the right mode structure to use. */
        mode = ggiGAGetGGIMode(head);

	/* Here we assume that prior checks prevent multiply overflow. */
	zbuf_vram = 
	  mode->virt.x * mode->virt.y * (GT_SIZE(res->props->sub.tank.gt)/8);

	pstate->vram_used += zbuf_vram + zbuf_align;

	return GALLOC_OK;
}
