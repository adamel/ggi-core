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
#include <ggi/internal/rm.h>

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
