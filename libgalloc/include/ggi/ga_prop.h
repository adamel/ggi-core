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



enum ggiGA_resource_type {

	/* defined by extension */
	GA_RT_SUBTYPE_MASK =	0x0000ffff,
	GA_RT_TYPE_MASK =	0x00ff0000,
#define	GA_RTSHIFT              16

	/* base frame */
	GA_RT_FRAME =		0x00010000,

	/* hardware buffers mask */
	GA_RT_BUFFER =		0x00020000,

	/* blitting-object */
	GA_RT_BOB =		0x00030000,

	/* Sprite/hw cursors */
	GA_RT_SPRITE =		0x00040000,

	/* video */
	GA_RT_VIDEO =		0x00050000,

	/* any window */
	GA_RT_WINDOW =		0x00060000,

	/* Hard to categorize resources */
	GA_RT_MISC =		0x00070000,

	/* Number of types.  Be sure to adjust. */
#define GA_RTNUM                8


	/* Subtypes of frame types */
	GA_RT_FRAME_DONTCARE  = 0x00010000,
#define GA_RTFRAMENUM           1


	/* Subtypes of (direct)buffer types */
	GA_RT_BUFFER_DONTCARE =	0x00020000,

	/* raw buffer */
	GA_RT_BUFFER_RAW =	0x00020001,

	/* zbuffer */
	GA_RT_BUFFER_ZBUFFER =	0x00020002,

	/* alpha-buffer */
	GA_RT_BUFFER_ABUFFER =	0x00020003,

	/* stencil-buffer */
	GA_RT_BUFFER_SBUFFER =	0x00020004,

	/* texture-buffer */
	GA_RT_BUFFER_TBUFFER =	0x00020005,

	/* left eye data */
	GA_RT_BUFFER_LSTEREO =	0x00020006,

	/* right eye data */
	GA_RT_BUFFER_RSTEREO =	0x00020007,

	/* generic drawing area in same format as the main fb */
	GA_RT_BUFFER_SWATCH =	0x00020008,

	/* Number of buffer subtypes.
           Be sure to adjust. */
#define GA_RTBUFFERNUM          9


	/* Swatch -- no subtypes yet. */
	GA_RT_SWATCH_DONTCARE =	0x00030000,
#define GA_RTSWATCHNUM          1


	/* Subtypes for sprite features */
	GA_RT_SPRITE_DONTCARE =	0x00040000,

	/* Hardware pointer cursor */
	GA_RT_SPRITE_POINTER =	0x00040001,

	/* Hardware text cursor */
	GA_RT_SPRITE_CURSOR =	0x00040002,

	/* True sprite (a-la C-64) */
	GA_RT_SPRITE_SPRITE =	0x00040003,

	/* Number of sprite subtypes.
           Be sure to adjust. */
#define GA_RTSPRITENUM          4



	/* Subtypes for video features */
	GA_RT_VIDEO_DONTCARE =	0x00050000,

	/* motion video */
	GA_RT_VIDEO_MOTION =	0x00050001,

	/* streaming video */
	GA_RT_VIDEO_STREAMING =	0x00050002,

	/* Number of sprite subtypes.
           Be sure to adjust. */
#define GA_RTVIDEONUM           3



	/* Subtypes for window features */
	GA_RT_WINDOW_DONTCARE =	0x00060000,

	/* YUV-Viewport */
	GA_RT_WINDOW_YUV =	0x00060001,

        /* Hardware address translation port (like display-sub) */
	GA_RT_WINDOW_MM =	0x00060002,

	/* Number of sprite subtypes.
           Be sure to adjust. */
#define GA_RTWINDOWNUM          3



	/* Subtypes for miscellaneous features */
	GA_RT_MISC_DONTCARE =   0x00070000,

	/* CRT ray position */
	GA_RT_MISC_RAYPOS =	0x00070001,

	/* CRT ray position auto-flip */
	GA_RT_MISC_RAYTRIG_SET =0x00070002,

	/* CRT ray position auto-pallette */
	GA_RT_MISC_RAYTRIG_PAL =0x00070003,

	/* VGA Splitline */
	GA_RT_MISC_SPLITLINE =	0x00070004,

	/* Hardware textmode font data */
	GA_RT_MISC_FONTCELL  =	0x00070005,

	/* Number of misc subtypes.
           Be sure to adjust. */
#define GA_RTMISCNUM            6

	/* Flag -- if set this is a motor resource,
	   otherwise it is a tank or carb resource. */
	GA_RT_MOTOR         =   0x80000000,

	/* Flag -- if set this is a carb resource,
	   otherwise it is a tank or motor resource. */
	GA_RT_CARB          =   0x40000000,

};

/* These are ordered as above */
#define GA_RTSTRINGS \
        "Unspecified Type",         /* GA_RT_DONTCARE  */     \
	"Main Framebuffer",         /* GA_RT_FRAME     */     \
	"Ancilary Buffer",          /* GA_RT_BUFFER    */     \
	"Blitting Object",	    /* GA_RT_BOB       */     \
        "Sprite",                   /* GA_RT_SPRITE    */     \
        "Video",                    /* GA_RT_VIDEO     */     \
        "Translation Window",       /* GA_RT_WINDOW    */     \
        "Miscellaneous"             /* GA_RT_MISC      */      

#define GA_RTFRAMESTRINGS \
        "Unspecified"               /* GA_RT_FRAME_DONTCARE */ 

#define GA_RTBUFFERSTRINGS \
        "Unspecified",              /* GA_RT_BUFFER_DONTCARE */   \
	"Raw",			    /* GA_RT_BUFFER_RAW	     */   \
        "Z",                        /* GA_RT_BUFFER_ZBUFFER  */   \
        "Alpha",                    /* GA_RT_BUFFER_ABUFFER  */   \
        "Stencil",                  /* GA_RT_BUFFER_SBUFFER  */   \
        "Texture",                  /* GA_RT_BUFFER_TBUFFER  */   \
        "Left Eye Stereo",          /* GA_RT_BUFFER_LSTEREO  */   \
        "Right Eye Stereo",         /* GA_RT_BUFFER_RSTEREO  */   \
	"Spare Drawing Space",      /* GA_RT_BUFFER_SWATCH   */

#define GA_RTSWATCHSTRINGS \
        "Unspecified"               /* GA_RT_SWATCH_DONTCARE */ 

#define GA_RTSPRITESTRINGS \
        "Unspecified",              /* GA_RT_SPRITE_DONTCARE */   \
        "Hardware Mouse Cursor",    /* GA_RT_SPRITE_POINTER  */   \
        "Hardware Text Cursor",     /* GA_RT_SPRITE_CURSOR   */   \
        "Basic Sprite"              /* GA_RT_SPRITE_SPRITE   */

#define GA_RTVIDEOSTRINGS \
        "Unspecified",              /* GA_RT_VIDEO_DONTCARE  */   \
        "Motion Source",            /* GA_RT_VIDEO_MOTION    */   \
        "Streaming Source",         /* GA_RT_VIDEO_STREAMING */

#define GA_RTWINDOWSTRINGS \
        "Unspecified",              /* GA_RT_WINDOW_DONTCARE */   \
	"YUV Viewport",             /* GA_RT_WINDOW_YUV      */   \
	"Address Translation Port"  /* GA_RT_WINDOW_MM       */

#define GA_RTMISCSTRINGS \
        "Unspecified",              /* GA_RT_MISC_DONTCARE   */     \
        "Ray Position",             /* GA_RT_MISC_RAYPOS     */     \
        "VBlank AutoFlip",          /* GA_RT_MISC_RAYTRIG_SET*/     \
        "VBlank AutoPalette",       /* GA_RT_MISC_RAYTRIG_PAL*/     \
        "Hardware Splitline",       /* GA_RT_MISC_SPLITLINE  */     \
        "Font Data"                 /* GA_RT_MISC_FONTCELL   */


#ifdef COMPILING_GALLOC_STUB_FUNCTIONS
static char *ggiGArtstrings[GA_RTNUM] = {GA_RTSTRINGS};
static char *GA_rtuninitstrings[1] = {"*no subtype*"};
static char *GA_rtframestrings[GA_RTFRAMENUM] = {GA_RTFRAMESTRINGS};
static char *GA_rtbufferstrings[GA_RTBUFFERNUM] = {GA_RTBUFFERSTRINGS};
static char *GA_rtswatchstrings[GA_RTSWATCHNUM] = {GA_RTSWATCHSTRINGS};
static char *GA_rtspritestrings[GA_RTSPRITENUM] = {GA_RTSPRITESTRINGS};
static char *GA_rtvideostrings[GA_RTVIDEONUM] = {GA_RTVIDEOSTRINGS};
static char *GA_rtwindowstrings[GA_RTWINDOWNUM] = {GA_RTWINDOWSTRINGS};
static char *GA_rtmiscstrings[GA_RTMISCNUM] = {GA_RTMISCSTRINGS};
static char **ggiGArtsubstrings[GA_RTNUM] = {
  GA_rtuninitstrings,
  GA_rtframestrings,
  GA_rtbufferstrings,
  GA_rtswatchstrings,
  GA_rtspritestrings,
  GA_rtvideostrings,
  GA_rtwindowstrings,
  GA_rtmiscstrings
};
#else
#if 0
extern char **ggiGArtstrings;
extern char **GA_rtframestrings;
extern char **GA_rtbufferstrings;
extern char **GA_rtswatchstrings;
extern char **GA_rtspritestrings;
extern char **GA_rtvideostrings;
extern char **GA_rtwindowstrings;
extern char **GA_rtmiscstrings;
extern char ***ggiGArtsubstrings;
#endif
#endif	/* COMPILING_GALLOC_C */


#define GA_RTSTRING(r) ggiGArtstrings[(r & GA_RT_TYPE_MASK) >> GA_RTSHIFT]
#define GA_RTSUBSTRING(r) ggiGArtsubstrings[(r & GA_RT_TYPE_MASK) >> GA_RTSHIFT][r & GA_RT_SUBTYPE_MASK]

enum ggiGA_storage_type {

	/* Bits that are used to talk to Galloc */
	GA_STORAGE_REQUEST_MASK =	0x00001F7F,

	/* Bits Galloc uses to talk back to caller. */
	GA_STORAGE_RESPONSE_MASK =	0xFFFFFFFF,

	/* Bits to mask real storage bits without cap bits */
	GA_STORAGE_STORAGE_MASK =	0x0000000F,


	/* Doesn't matter how the resource is stored. */
	GA_STORAGE_DONTCARE =		0x00000000,

	/* On disk or other slow device. */
	GA_STORAGE_SECONDARY =		0x00000001,

	/* Offboard storage in swap or RAM. */
	GA_STORAGE_VIRT =		0x00000002,

	/* Data is stored in a physical RAM buffer */
	GA_STORAGE_RAM =		0x00000004,

	/* Onboard storage -- data is on the other side of the BUS */
	GA_STORAGE_VRAM =		0x00000008,


	/* capable of hardware accelerated transfer to the card */
	GA_STORAGE_TRANSFER =		0x00000010,

	/* capable of MMIO or other direct random access */
	GA_STORAGE_DIRECT =		0x00000020,

	/* Readonly resource - means you can e.g. set an image to a sprite,
	 * so it has at least one, but that's it!
	 */
	GA_STORAGE_READONLY =		0x00000040,


	/* Don't store resource on disk */
	GA_STORAGE_NODISK =		0x00000100,

	/* Don't store resource anywhere else in the world */
	GA_STORAGE_NONETWORK =		0x00000200,

	/* Don't store resource on any slow device */
	GA_STORAGE_NOSECONDARY = (GA_STORAGE_NODISK | GA_STORAGE_NONETWORK),

	/* Don't store resource in virtual ram */
	GA_STORAGE_NOVIRT =		0x00000400,

	/* Don't store resource in physical ram */
	GA_STORAGE_NORAM =		0x00000800,

	/* Don't store resource onboard */
	GA_STORAGE_NOVRAM =		0x00001000,
};


enum ggiGA_storage_share {
	GA_SHARE_REQUEST_MASK	= 0x0000000F,
	GA_SHARE_RESPONSE_MASK	= 0xFFFFFFFF,

	/* Force resource never to share the storage */
	GA_SHARE_FORCEDONTSHARE	= 0x00000001,

	/* The resource has to be copyied before writing. This is i.e.
	 * necessary, when you share the resource with an read-only one. 
	 */
	GA_SHARE_COPYONWRITE	= 0x00000002,

	/* This resource is capable to be shared.
	 * NEVER set it - only ggiGACheck() does this!
	 */
	GA_SHARE_SHAREABLE	= 0x00000010,

	/* Set by ggiGASet(), if resource is shared
	 * and it doesn't allow any modifications in the
	 * size, place and layout of storage.
	 * This flag combines the meaning, that the resource _is_
	 * shared and being the GA_STATE_NOCHANGE flag.
	 */
	GA_SHARE_SHARED		= 0x00000020,
};





#define ggiGA_TYPE(r)		(r->res_type & GA_RT_TYPE_MASK)
#define ggiGA_SUBTYPE(r)	(r->res_type & GA_RT_SUBTYPE_MASK)
#define ggiGA_TAG(r)		(r->res_state & GA_STATE_TAG_MASK)

/* Behavior control information between Galloc/higher level. */
enum ggiGA_resource_state {

	/* Bits that are used to talk to Galloc */
	GA_STATE_REQUEST_MASK =		0x00003300,

	/* Bits Galloc uses to talk back to caller. */
	GA_STATE_RESPONSE_MASK =	0xFFFFFF00,

	/* Tag for complex resources */
	GA_STATE_TAG_MASK =		0x000000FF,


	/* This resource is in-service and must not be disturbed. */
	GA_STATE_NORESET =		0x00000100,

	/* Don't bother modifying this resource, if
	 * it fails as is, it fails.
	 */
	GA_STATE_NOCHANGE =		0x00000200,



	/* This resource request was altered due to
	 * failure or GGI_AUTO
	 */
	GA_STATE_MODIFIED =		0x00000400,

	/* This resource request failed. */
	GA_STATE_FAILED =		0x00000800,



	/* This resource modifies or refers to the last
	 * resource in the list that did not have this flag set.
	 */
	GA_STATE_SEEABOVE =		0x00001000,

	/* Upper bounds cap resource */
	GA_STATE_CAP =		        0x00002000,
};






/* "Public" resource structure.  GAlloc's linked list management won't hose
 * up if these are altered.  These are for extension writers.  End users, you
 * are best using your extension APIs to access these values.  You may really
 * confuse some extensions/targets if you access them directly.
 */

enum ggiGA_coordbase {
	/* all coordinates are given in units or sub-units,
	 * where "unit" is either pixel or dot.
	 */
	GA_COORDBASE_UNIT       = 0x0000,
	GA_COORDBASE_UNITS      = 0x0000,
	GA_COORDBASE_SUBUNIT    = 0x0001,
	GA_COORDBASE_SUBUNITS   = 0x0001,


	/* all coordinates are given in pixels */
	GA_COORDBASE_PIXEL      = 0x0000,
	GA_COORDBASE_PIXELS     = 0x0000,

	/* all coordinates are given in dots */
	GA_COORDBASE_DOT        = 0x0002,
	GA_COORDBASE_DOTS       = 0x0002,

	/* all coordinates are given in millimeters */
	GA_COORDBASE_MILLIMETER = 0x0004,

	/* all coordinates are given in micrometers */
	GA_COORDBASE_MICROMETER = 0x0006,

	/* all coordinates are given in 1/64th inches */
	GA_COORDBASE_1_64_INCH  = 0x0008,
};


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


/* To be fair, these are more than just "ROPS" in the classical sense.

   The least signifigant word came to me in a godlike vision of a large
   glistening haddock, which said "humanity should have thought of this 
   on it's own," and then proceeded to whack me on the head.  Actually
   I lied.  This bears resemblance to the matrox boolean ops table,
   which seems to me to be pretty much the clearly most logical way to
   structure things.

*/
enum ggiGA_rop {

  /* Boolean operations on two primary operands. */

  /* TODO: Convenience macros to convert between truth table & flag needed. */

  ROP_TRUTHTABLE_0000 = 0x00000001,
  ROP_ZERO            = 0x00000001,
  ROP_FALSE           = 0x00000001,
  ROP_TRUTHTABLE_0001 = 0x00000002,
  ROP_NOR             = 0x00000002,
  ROP_TRUTHTABLE_0010 = 0x00000004,
  ROP_TRUTHTABLE_0011 = 0x00000008,
  ROP_NOT_SOURCE      = 0x00000008,
  ROP_NOT_OPERAND1    = 0x00000008,
  ROP_TRUTHTABLE_0100 = 0x00000010,
  ROP_TRUTHTABLE_0101 = 0x00000020,
  ROP_NOT_DEST        = 0x00000020,
  ROP_NOT_OPERAND2    = 0x00000020,
  ROP_TRUTHTABLE_0110 = 0x00000040,
  ROP_XOR             = 0x00000040,
  ROP_TRUTHTABLE_0111 = 0x00000080,
  ROP_NAND            = 0x00000080,
  ROP_TRUTHTABLE_1000 = 0x00000100,
  ROP_AND             = 0x00000100,
  ROP_TRUTHTABLE_1001 = 0x00000200,
  ROP_XNOR            = 0x00000200,
  ROP_TRUTHTABLE_1010 = 0x00000400,
  ROP_DEST            = 0x00000400,
  ROP_OPERAND2        = 0x00000400,
  ROP_TRUTHTABLE_1011 = 0x00000800,
  ROP_TRUTHTABLE_1100 = 0x00001000,
  ROP_SOURCE          = 0x00001000,
  ROP_OPERAND1        = 0x00001000,
  ROP_TRUTHTABLE_1101 = 0x00002000,
  ROP_TRUTHTABLE_1110 = 0x00004000,
  ROP_OR              = 0x00004000,
  ROP_TRUTHTABLE_1111 = 0x00008000,
  ROP_ONE             = 0x00008000,
  ROP_TRUE            = 0x00008000,

  /* Pixel-wide ROP capabilities */

  /* Keying and math -- per-operand */
  ROP_KEYVAL_OPERAND1    = 0x00010000, /* Can key on the first operand */
  ROP_KEYVAL_SOURCE      = 0x00010000, 
  ROP_KEYMASK_OPERAND1   = 0x00020000, /* Can mask key on the first operand */
  ROP_KEYMASK_SOURCE     = 0x00020000, 

  ROP_COEFF_OPERAND1     = 0x00040000, /* Can apply a cooefficient to first */
  ROP_COEFF_SOURCE       = 0x00040000, /* operand.  Implies Alpha channel   */
  ROP_ALPHA_OPERAND1     = 0x00040000, /* used if approved for use with an  */
  ROP_ALPHA_SOURCE       = 0x00040000, /* alpha-carrying tank.              */
  
  ROP_THRESH_OPERAND1    = 0x00080000, /* Can apply threshold to the first   */
  ROP_THRESH_SOURCE      = 0x00080000, /* operand.  Implies Z channel used   */
  ROP_DEPTH_OPERAND1     = 0x00080000, /* if approved for use with an        */
  ROP_DEPTH_SOURCE       = 0x00080000, /* Z-carrying tank.                   */
  
  ROP_KEYVAL_OPERAND2    = 0x00100000, /* Can key on the second operand      */
  ROP_KEYVAL_DEST        = 0x00100000, 
  ROP_KEYMASK_OPERAND2   = 0x00200000, /* Can mask key on the second operand */
  ROP_KEYMASK_DEST       = 0x00200000, 
  
  ROP_COEFF_OPERAND2     = 0x00400000, /* Can apply a cooefficient to second */
  ROP_COEFF_DEST         = 0x00400000, /* operand.  Implies Alpha channel    */
  ROP_ALPHA_OPERAND2     = 0x00400000, /* used if approved for use with an   */
  ROP_ALPHA_DEST         = 0x00400000, /* alpha-carrying tank or frame.      */
  
  ROP_THRESH_OPERAND2    = 0x00080000, /* Can apply threshold to the second  */
  ROP_THRESH_DEST        = 0x00080000, /* operand.  Implies Z channel used   */
  ROP_DEPTH_OPERAND2     = 0x00080000, /* if approved for use with an        */
  ROP_DEPTH_DEST         = 0x00080000, /* Z-carrying tank.                   */
  
  /* Keying and math -- both operands */
  ROP_ADD                = 0x01000000, /* Can add operands to form result    */
  ROP_KEY_CMP            = 0x02000000, /* Can key on compare                 */
  
  /* Stuff for pattern fills/filters.  Operand 1 only. */
  ROP_TESSLATE           = 0x10000000, /* Can tesslate (pattern fill/filter) */
  ROP_XWRAP              = 0x20000000, /* Can rotate/wrap/pin horizontally   */
  ROP_YWRAP              = 0x40000000, /* Can rotate/wrap/pin vertically     */

  /* Companion flags designate the ROP is part of a pipeline. */
  ROP_OPERAND1_AUX       = 0x04000000, /* Preprocesses another ROP's op1 */
  ROP_SOURCE_AUX         = 0x04000000,
  ROP_OPERAND2_AUX       = 0x08000000, /* Preprocesses another ROP's op2 */
  ROP_DEST_AUX           = 0x08000000,
  ROP_AUX                = 0x0c000000, /* Runs side by side another ROP */
  
  /* Common combos (Principle of least surprise) */
  ROP_ALPHA_CHANNEL      = 0x01440000, /* 2-operand ALPHA blend (assuming  */
  ROP_ALPHA	         = 0x01440000, /* tanks/frame are alpha-carrying.) */
  ROP_ALPHA_AUX          = 0x0d440000, /* Alpha with separate buffer.      */
  
  ROP_Z_CHANNEL          = 0x02880000, /* 2-operand Z, in-channel          */
  ROP_Z_AUX              = 0x0e880000, /* 2-operand Z, separate buffer     */
  ROP_Z                  = 0x0e880000, 

  /* This flag must not be set for the above to be valid. */
  ROP_ALT                = 0x80000000, /* Reserved for future use. */

  ROP_NOP                = 0x00000000, /* This rop does nothing. */
  
};

/* Adjusters are kind of weird -- at first glance, they seem to 
   promise more than any target could offer.  But in context, when
   tanks (which have a graphtype and perhaps even a db/pixelformat) have 
   been approved and the motor is either attached implicitly to the 
   main framebuffer or another tank, then both operands and the destination
   have limited options as far as graphtype.  If we cannot express the
   full capabilities without over-promising functionality, because these 
   graphtypes are too generic (e.g GT_AUTO), then we simply have more 
   then one carb, each handling a specific subset of graphtype combination. */
enum ggiGA_adjuster {

  ADJ_BACKASS_WORDS      = 0x0001, /* Can undo "Windows format" LSBF words */
  ADJ_DEPTH_UPSIZE       = 0x0002, /* Can adjust depth upwards */
  ADJ_DEPTH_DOWNSIZE     = 0x0004, /* Can adjust depth downwards */
  ADJ_USE_OWN_CLUT       = 0x0008, /* Can use an internal CLUT of its own */
  ADJ_COLORSPACE         = 0x0010, /* Can adjust colorspace */
  ADJ_PIXFMT_OMNIPRESENT = 0x0020, /* Can translate very common pixelformats */
  ADJ_PIXFMT_COMMON      = 0x0040, /* Can translate common pixelformats. */
  ADJ_PIXFMT_WELLKNOWN   = 0x0080, /* Can translate non-rare pixelformats. */
  ADJ_PIXFMT_WELLDEFINED = 0x0100, /* Can translate non-quirky pixelformats. */
  ADJ_PIXFMT_ALL         = 0x0200, /* Can translate just about anything. */
  ADJ_ENDIAN4            = 0x1000, /* Can reverse endianness */ 
  ADJ_ENDIAN8            = 0x2000,
  ADJ_ENDIAN16           = 0x4000,
  ADJ_ENDIAN32           = 0x8000,
  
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





/* Convinient macros to simplify access to the flags member below.
 */
#define GA_FLAG(props)				props->flags


/* Bit 1 */
#define GA_FLAG_SET_UNIT(val)			(val & 0x0001)
#define GA_FLAG_GET_UNIT(props)			(GA_FLAGS(props) & 0x0001)

/* Bit 2-4 */
#define GA_FLAG_SET_COORDBASE(val)		(val & 0x000E)
#define GA_FLAG_GET_COORDBASE(props)		(GA_FLAG(props) & 0x000E)

/* Bit 5-8 */
/* reserved for future development */

/* resource specific meanings */

/* libOVL:
 */

/* Bit 9 */
#define GA_FLAG_SET_AUTOTRACK(val)		((val << 8) & 0x0100)
#define GA_FLAG_GET_AUTOTRACK(props)		((GA_FLAG(props) & 0x0100) >> 8)


/* libBUF:
 */

/* Bit 9-16 */
#define GA_FLAG_SET_BUF_FLAGS(val)		(((uint32)(val) << 8) & 0xFF00))
#define GA_FLAG_GET_BUF_FLAGS(props)		((GA_FLAG(props) & 0xFF00) >> 8)

/* Bit 9 */
#define GA_FLAG_SET_SIGNNESS(val)		(((uint32)(val) << 8) & 0x0100)
#define GA_FLAG_GET_SIGNNESS(props)		((GA_FLAG(props) & 0x0100) >> 8)

/* Bit 10-11 */
#define GA_FLAG_SET_STEREO(val)			(((uint32)(val) << 8) & 0x0600)
#define GA_FLAG_GET_STEREO(props)		((GA_FLAG(props) & 0x0600) >> 8)

/* Bit 12- */




/* Bit 10-16 */
/* currently unused by all resources */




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
	 *
	 * Bit 1: unit or subunit
	 * Bit 2-4: coordinate base (dot, pixel, um, mm or 1/64th inches)
	 * Bit 5-8: reserved for future development
	 * Bit 9-16: resource specific meaning
	 *
	 * Bit 9: autotrack feature for GA_RT_SPRITE_POINTER
	 * Bit 9: autotrack feature for GA_RT_SPRITE_CURSOR
	 */
	uint16 flags;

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
