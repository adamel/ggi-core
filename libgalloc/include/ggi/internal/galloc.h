/*
******************************************************************************

   LibGalloc: extension internals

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

#ifndef _GGI_GALLOC_INT_H
#define _GGI_GALLOC_INT_H

#include <ggi/internal/internal.h>
#include <ggi/internal/mmutil/rm.h>

#define HAVE_STRUCT_GALLOC
#include <ggi/galloc.h>

__BEGIN_DECLS

/* Exported variables */
#ifdef BUILDING_LIBGALLOC
extern ggi_extid    _gallocID;
#else
IMPORTVAR ggi_extid _gallocID;
#endif

__END_DECLS


typedef int (GACheck_callback)(ggi_visual_t vis,
			       ggiGA_resource_handle handle,
			       ggiGA_resource_handle compound,
			       ggiGA_resource_handle lastmode,
			       void **checkstate);
typedef int (GASet_callback)(ggi_visual_t vis, 
			     ggiGA_resource_handle handle,
			     ggiGA_resource_handle compound,
			     ggiGA_resource_handle lastmode,
			     void **setstate);

typedef int (GARelease_callback)(ggi_visual_t vis,
                                 ggiGA_resource_handle handle);

int ggiGACheck_template(ggi_visual_t vis, ggiGA_resource_list request,
			ggiGA_resource_list *result, GACheck_callback *check);

int ggiGASet_template(ggi_visual_t vis, ggiGA_resource_list request,
		      ggiGA_resource_list *result, GASet_callback *set);

int ggiGARelease_template(ggi_visual_t vis, ggiGA_resource_list *list,
			  ggiGA_resource_handle *handle,
			  GARelease_callback *release);







/* Internal data type.  Nothing but GAlloc may manipulate these things.
   Any access to these things must be through GAlloc API functions.
   This keeps us from losing our minds.  */
struct ggiGA_resource {

	enum ggiGA_resource_type res_type;	/* See ggiGAGetType */
	enum ggiGA_resource_state res_state;	/* See ggiGAGetState */

	/* Will accept types of storage */
	enum ggiGA_storage_type storage_ok;
	enum ggiGA_storage_share storage_share;

	/* next resource -- see typedef in ggi/galloc.h */
	ggiGA_resource_handle next;

	/* The visual this resource contains to */
	ggi_visual_t vis;        

	/* usage-counter: 0 indicates, that the resource is
	 * not or have to be allocated. counter > 1 means,
	 * that this resource is SHARED.
	 */
	int res_count;

	/* Either (sub-)pixel or (sub-)dot. This is the coordbase
	 * this resource is stored and handled internally through
	 * all extensions.
	 */
	uint16 cb;

	/* the properties of this resource */
	struct ggiGA_resource_props *props;

	void *priv;
	size_t priv_size;
};

typedef int (GACheck)(ggi_visual_t vis, ggiGA_resource_list request,
		      ggiGA_resource_list *result);
typedef int (GASet)(ggi_visual_t vis, ggiGA_resource_list request,
		    ggiGA_resource_list *result);
typedef int (GARelease)(ggi_visual_t vis, ggiGA_resource_list *list,
			ggiGA_resource_handle *handle);
typedef int (GAanprintf)(ggi_visual_t vis, ggiGA_resource_list request, 
			 size_t size, char *format, char **out);
/* This one is private, for use by ggiGAAddMode */
typedef int (GA_Mode)(ggi_visual_t vis, ggiGA_resource_handle *out);

/* This one is private, for use by  ggiGASearchShareable */
typedef int (GACheckIfShareable)(ggi_visual_t vis,
			    ggiGA_resource_handle reshandle,
			    ggiGA_resource_handle tocompare);

typedef struct gallocpriv {
	GACheck		*check;
	GASet		*set;
	GARelease	*release;
	GAanprintf	*anprintf;
	GA_Mode		*_mode;
	GACheckIfShareable	*checkifshareable;

	/* The list of currently allocated resources in this visual */
	ggiGA_resource_list current_reslist;

	/* pointer to the dummyfunc() */
	void *dummy;

	/* Here a sublib can store visual specific private data. */
	void *priv;
} gallocpriv;


/* Used to access the gallocpriv structure for a particular visual. */
#define LIBGGI_GALLOCEXT(vis)	((gallocpriv *)LIBGGI_EXT((vis),_gallocID))
#define LIBGALLOC_RESLIST(vis)	LIBGGI_GALLOCEXT(vis)->current_reslist


#include <ggi/internal/galloc_ops.h>



/* ACTUALLY INTERNAL STUFF */


/* Strings for ggiGAAnprintf */
#define GA_RTSTRINGS \
        "Unspecified Type",         /* GA_RT_DONTCARE  */     \
	"Main Framebuffer",         /* GA_RT_FRAME     */     \
	"Ancilary Buffer",          /* GA_RT_BUFFER    */     \
	"Blitting Object",	    /* GA_RT_BOB       */     \
        "Sprite",                   /* GA_RT_SPRITE    */     \
        "Video",                    /* GA_RT_VIDEO     */     \
        "Translation Window",       /* GA_RT_WINDOW    */     \
        "Miscellaneous",            /* GA_RT_MISC      */     \
        "Renderer"                  /* GA_RT_MISC      */      


#define GA_RTFRAMESTRINGS \
        "Unspecified"               /* GA_RT_FRAME_DONTCARE */ 

#define GA_RTBUFFERSTRINGS \
        "Unspecified",              /* GA_RT_BUFFER_DONTCARE */   \
	"Raw",			    /* GA_RT_BUFFER_RAW	     */   \
        "Z",                        /* GA_RT_BUFFER_ZBUFFER  */   \
        "Alpha",                    /* GA_RT_BUFFER_ABUFFER  */   \
        "Stencil",                  /* GA_RT_BUFFER_SBUFFER  */   \
        "Texture",                  /* GA_RT_BUFFER_TBUFFER  */   \
	"Spare Drawing Space",      /* GA_RT_BUFFER_SWATCH   */

#define GA_RTBOBSTRINGS \
        "Unspecified"               /* GA_RT_BOB_DONTCARE */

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

#define GA_RTRENDERERSTRINGS \
        "Unspecified"               /* GA_RT_RENDERER_DONTCARE */   \
        "GGI drawop renderer"       /* GA_RT_RENDERER_DRAWOPS  */ 


#ifdef COMPILING_GALLOC_STUB_FUNCTIONS

static char *ggiGArtstrings[GA_RTNUM] = {GA_RTSTRINGS};
static char *GA_rtuninitstrings[1] = {"*no subtype*"};
static char *GA_rtframestrings[GA_RTFRAMENUM] = {GA_RTFRAMESTRINGS};
static char *GA_rtbufferstrings[GA_RTBUFFERNUM] = {GA_RTBUFFERSTRINGS};
static char *GA_rtbobstrings[GA_RTBOBNUM] = {GA_RTBOBSTRINGS};
static char *GA_rtspritestrings[GA_RTSPRITENUM] = {GA_RTSPRITESTRINGS};
static char *GA_rtvideostrings[GA_RTVIDEONUM] = {GA_RTVIDEOSTRINGS};
static char *GA_rtwindowstrings[GA_RTWINDOWNUM] = {GA_RTWINDOWSTRINGS};
static char *GA_rtmiscstrings[GA_RTMISCNUM] = {GA_RTMISCSTRINGS};
static char *GA_rtrendererstrings[GA_RTRENDERERNUM] = {GA_RTRENDERERSTRINGS};
static char **ggiGArtsubstrings[GA_RTNUM] = {
	GA_rtuninitstrings,
	GA_rtframestrings,
	GA_rtbufferstrings,
	GA_rtbobstrings,
	GA_rtspritestrings,
	GA_rtvideostrings,
	GA_rtwindowstrings,
	GA_rtmiscstrings,
	GA_rtrendererstrings
};

#else
#if 0
extern char **ggiGArtstrings;
extern char **GA_rtframestrings;
extern char **GA_rtbufferstrings;
extern char **GA_rtbobstrings;
extern char **GA_rtspritestrings;
extern char **GA_rtvideostrings;
extern char **GA_rtwindowstrings;
extern char **GA_rtmiscstrings;
extern char **GA_rtrendererstrings;
extern char ***ggiGArtsubstrings;
#endif
#endif	/* COMPILING_GALLOC_C */

#define GA_RTSTRING(r) ggiGArtstrings[(r & GA_RT_TYPE_MASK) >> GA_RTSHIFT]
#define GA_RTSUBSTRING(r) ggiGArtsubstrings[(r & GA_RT_TYPE_MASK) >> GA_RTSHIFT][r & GA_RT_SUBTYPE_MASK]



struct ggiGA_sharemap {
	struct ggiGA_resource ***sharemap;

	uint32 have_vis_space;
	uint32 used_vis_space;
	uint32 have_tag_space;
	uint32 used_tag_space;
	uint32 have_shared_space;
	uint32 used_shared_space;
};

#define GA_TYPE_UNKNOWN	(1 << 0)
#define GA_TYPE_1D	(1 << 1)
#define GA_TYPE_2D	(1 << 2)

struct ggiGA_shareable_types {
	/* the type can shared with... */
	enum ggiGA_resource_type type1;

	/* ... this type */
	enum ggiGA_resource_type type2;

	/* 1D- or 2D-resource */
	int dimension1, dimension2;
};


/* Search for a matching resource that can share with the given one.
 * ret_handle is NULL on failure.
 * If return value is > 0, then we have to allocate
 * ret-val * colordepth bytes to be able to share with.
 * Note, that the allocation process may fail (i.e. when there is
 * not enough space).
 */
int ggiGASearchShareable(ggi_visual_t vis, ggiGA_resource_list reslist,
			 ggiGA_resource_handle handle,
			 ggiGA_resource_handle *ret_handle);


/* Let the "toshare" -resource share with the "shareable" one.
 * Returns GALLOC_OK, when successful.
 */
int ggiGADoShare(ggiGA_resource_handle shareable,
		 ggiGA_resource_handle toshare);


/* Unshares the resource, so that it can be released as usual.
 */
int ggiGAUndoShare(ggiGA_resource_list list,
		   ggiGA_resource_handle handle);


#endif /* _GGI_GALLOC_INT_H */
