/* $Id$
******************************************************************************
   THIS FILE IS A NASTY TEMPORARY HACK, PLEASE FIX ALL SUBLIBS ASAP
******************************************************************************
*/

#ifndef _GGI_INTERNAL_DLPROTOS_H_
#define _GGI_INTERNAL_DLPROTOS_H_

#include <ggi/internal/dltypes.h>

ggifunc_setreadframe	GGI_default_setreadframe;
ggifunc_setwriteframe	GGI_default_setwriteframe;

ggifunc_mapcolor	GGImapcolor;
ggifunc_unmappixel	GGIunmappixel;

ggifunc_drawpixel_nc	GGIdrawpixel_nc;
ggifunc_drawpixel	GGIdrawpixel;
ggifunc_putpixel_nc	GGIputpixel_nc;
ggifunc_putpixel	GGIputpixel;
ggifunc_getpixel	GGIgetpixel;

ggifunc_putc		GGIputc;
ggifunc_getcharsize	GGIgetcharsize;

ggifunc_drawline	GGIdrawline;
ggifunc_drawhline_nc	GGIdrawhline_nc;
ggifunc_drawhline	GGIdrawhline;
ggifunc_puthline	GGIputhline;
ggifunc_gethline	GGIgethline;
ggifunc_drawvline_nc	GGIdrawvline_nc;
ggifunc_drawvline	GGIdrawvline;
ggifunc_putvline	GGIputvline;
ggifunc_getvline	GGIgetvline;

ggifunc_copybox		GGIcopybox;

#endif /* _GGI_INTERNAL_DLPROTOS_H_ */
