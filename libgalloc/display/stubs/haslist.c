/*
******************************************************************************

   LibGAlloc implementation for "stubs" target -- Master resource list.
  
   Copyright (c) 2001 Brian S. Julin		[bri@tull.umassp.edu]
   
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

static struct ggiGA_resource_props zcarb_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_SWAP,
};

static struct ggiGA_resource zcarb_res = {
  res_type: GA_RT_BUFFER_ZBUFFER | GA_RT_CARB,
  res_state: GA_STATE_SEEABOVE | 1,
  next: NULL,
  props: &zcarb_props,
};

static struct ggiGA_resource_props zbuf_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_SWAP,
};

static struct ggiGA_resource zbuf_res = {
  res_type: GA_RT_BUFFER_ZBUFFER,
  res_state: GA_STATE_SEEABOVE,
  next: &zcarb_res,
  props: &zbuf_props,
};

static struct ggiGA_resource_props alphacarb_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_SWAP,
};

static struct ggiGA_resource alphacarb_res = {
  res_type: GA_RT_BUFFER_ABUFFER | GA_RT_CARB,
  res_state: GA_STATE_SEEABOVE | 1,
  next: &zbuf_res,
  props: &alphacarb_props,
};

static struct ggiGA_resource_props alphabuf_props = {
  storage_ok:   GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_SWAP,
};

static struct ggiGA_resource alphabuf_res = {
  res_type: GA_RT_BUFFER_ABUFFER,
  res_state: GA_STATE_SEEABOVE,
  next: &alphacarb_res,
  props: &alphabuf_props,
};

static struct ggiGA_mode mode_priv = {
  mode: {
    frames:	GGI_AUTO,
    visible:	{ GGI_AUTO, GGI_AUTO },
    virt:	{ GGI_AUTO, GGI_AUTO },
    size:	{ GGI_AUTO, GGI_AUTO },
    graphtype:	GT_AUTO,
    dpp:	{ GGI_AUTO, GGI_AUTO },
  }
};

static struct ggiGA_resource frame_res = {
  res_type: GA_RT_FRAME,
  priv: &mode_priv,
  priv_size: sizeof(struct ggiGA_mode),
  next: &alphabuf_res
};

static struct ggiGA_resource_props drawops_motor_props = {
  sub: {
    motor: {
      mul_min: {1, 1},
      mul_max: {1, 1},
      div_min: {1, 1},
      div_max: {1, 1},
    }
  },
  storage_ok:   GA_STORAGE_VRAM | GA_STORAGE_SWAP,
  storage_need: GA_STORAGE_VRAM | GA_STORAGE_SWAP,
};

static struct ggiGA_resource drawops_motor_res = {
  res_type: GA_RT_RENDERER_DRAWOPS | GA_RT_MOTOR,
  res_state: 1,
  next: &frame_res,
  props: &drawops_motor_props
};

ggiGA_resource_list stubs_haslist = &drawops_motor_res;
