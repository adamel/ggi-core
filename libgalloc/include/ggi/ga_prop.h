/*
******************************************************************************

   LibGalloc: extension properties header file

   Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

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

#ifndef _GGI_GALLOC_PROP_H
#define _GGI_GALLOC_PROP_H

#include <ggi/ggi.h>

__BEGIN_DECLS


#include <ggi/ga_types.h>



struct ggiGA_tank_props {

	union {
		ggi_coord area;
		uint32 linear;
	} buf_snap;

	/* A vague description of the buffer pixel format */
	ggi_graphtype gt;

	/* Pointer to a *shared* detailed description of the pixel format */
	ggi_directbuffer *db;

	/* Pointers to access buffer data.
	   These are surrogates to the pointers in the shared *db */
	void *read, *write;
};


struct ggiGA_motor_props {

	/* When positioned and sized on the screen, some features must 
	 * be positioned and sized on a snap grid.  The units of these
	 * snaps are dots/div_max, so the dpp value must be taken 
	 * into account when using.
	 */
	ggi_coord pos_snap;	/* Size of grid for positioning */
	ggi_coord size_snap;	/* Size of grid for sizing */
	ggi_coord grid_start;	/* Upper left of the snap grid */
	ggi_coord grid_size;	/* Size of the snap grid */

	/* For resources that support pixeldoubling/scaling or for video 
	 * overlay windows that run on their own scan frequency, these 
	 * define the available scaling factors.  These factors are
	 * applied to dots, not pixels, so the dpp value must be 
	 * taken into account when using.
	 */
	ggi_coord mul_min, mul_max;	/* dot double, triple, etc. */
	ggi_coord div_min, div_max;	/* Sub-dot resolution (scan windows) */

	/* Available raster operations e.g. XOR with current screen data. */
	uint32 rops;
};


struct ggiGA_carb_props {

	/* The 3-node "tree" structure depends on the values of 
	 * ROP_OPERAND1_AUX and ROP_OPERAND2_AUX.  More later.
	 */
	struct { 
		enum ggiGA_rop rop_can;
		enum ggiGA_rop rop_must;
		enum ggiGA_adjuster adj_can;
		enum ggiGA_adjuster adj_must;
	} left, middle, right;
};





/* Flag value registry */
enum ggiGA_flags {

  /* Common flags */


  /* MOTORS */

  /* These flags apply to all motors, but not to tanks/carbs. */
  GA_FLAG_UNIT_MASK		= 0x00000001, /* unit or subunit */
  GA_FLAG_COORDBASE_MASK	= 0x0000000E,


  /* CARBS */

  /* TANKS */

  /* These flags apply to all tanks, but not to carbs. */
  GA_FLAG_STEREO_NOT    	= 0x00000000,
  GA_FLAG_STEREO_LEFT   	= 0x00000001,
  GA_FLAG_STEREO_RIGHT  	= 0x00000002,




  /* Buffer specific flags (libbuf) */

  /* MOTORS */

  /* CARBS */

  /* These flags apply to certain carbs, mostly buffers */
  GA_FLAG_UNSIGNED		= 0x00000000,
  GA_FLAG_SIGNED		= 0x00000001,
  GA_FLAG_REVERSE_SENSE		= 0x00000002, /* > vs <  */
  GA_FLAG_DEST_WINS		= 0x00000004, /* > vs >= */
  GA_FLAG_DISPOSE		= 0x00000008, /* Throw away src value */
  GA_FLAG_TOGGLE_SIGNED		= 0x00000010, /* Can toggle from default */
  GA_FLAG_TOGGLE_REVERSE_SENSE	= 0x00000020,     
  GA_FLAG_TOGGLE_DEST_WINS	= 0x00000040,     
  GA_FLAG_TOGGLE_DISPOSE   	= 0x00000080,

  /* These flags apply only to GA_RT_BUFFER_ABUFFER carbs */
  GA_FLAG_ALPHA_OVER		= 0x00000100,
  GA_FLAG_ALPHA_UNDER		= 0x00000200,
  GA_FLAG_ALPHA_IN		= 0x00000400,
  GA_FLAG_ALPHA_OUT		= 0x00000800,
  GA_FLAG_ALPHA_ATOP		= 0x00001000,
  GA_FLAG_ALPHA_XOR		= 0x00002000,
  GA_FLAG_ALPHA_PLUS		= 0x00004000,
  GA_FLAG_ALPHA_PRECISE		= 0x00008000,


  /* TANKS */


  /* Overlay specific flags (libovl) */

  /* MOTORS */

  /* This flag applies only to GA_RT_SPRITE_POINTER/CURSOR motors */
  GA_FLAG_AUTOTRACK		= 0x00000100,

  /* priority flag (motors only) */
  GA_FLAG_ALWAYS_ON_TOP		= 0x00000200,

  /* CARBS */

  /* TANKS */



  /* Bob specific flags (libblt) */

  /* MOTORS */

  /* CARBS */

  /* TANKS */

};


#define GA_FLAG(props)				props->flags





struct ggiGA_resource_props {

	/* Must support types of storage */

	/* Brian: Please move this into the docs:
	 *
	 * >From user:
	 * storage_ok "I know how to use this type of storage,
	 *            so it OK to give it to me, I will find
	 *            it useful"
	 *
	 * storage_need "I need this type of storage, or I cannot use
	 *              what you give me at all, so if you cannot get it,
	 *              then you should just fail the resource"
	 *
	 * >From LibGalloc (successful resource):
	 * storage_ok    "This is the kind of storage that I managed to get.
	 *                It is OK to use the resource and assume that this
	 *                is the type of storage you did get."
	 *
	 * storage_need  <unchanged>
	 *
	 * >From LibGalloc (failed resource):
	 * storage_ok    "This is as close as I would have been able to get to
	 *                your request.  This much would have been OK."
	 *
	 * storage_need  "Things would have worked if you had only insisted on this
	 *                type of storage, instead of what you did insist on.  In
	 *                order to get requests approved, I need you to only use
	 *                these bits."
	 */

	enum ggiGA_storage_type storage_need;
	enum ggiGA_storage_type storage_ok;

	/* bits to control sharing by the user */
	enum ggiGA_storage_share storage_share;

	/* Common attributes */
	uint16 qty;

	/* Bits of "flags":
	 */
	uint32 flags;

	/* On the way into a request, this is the desired size, 
	   when returned back from gallocation, this is the
	   maximum size.  Units for tanks are in pixels; Units for motors
	   are in dots/max_div. */
	union {
		ggi_coord area;
		uint32 linear;
	} size;

	/* Possible sub-property structure. */
	union {
		struct ggiGA_motor_props motor;
		struct ggiGA_carb_props carb;
		struct ggiGA_tank_props tank;
	} sub;
};


struct ggiGA_mode {
	ggi_mode mode;
	ggi_directbuffer db;
};


__END_DECLS


#endif	/* _GGI_GALLOC_PROP_H */
