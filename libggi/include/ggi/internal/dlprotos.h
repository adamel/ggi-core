#ifndef _GGI_INTERNAL_DLPROTOS_H_
#define _GGI_INTERNAL_DLPROTOS_H_

#include <ggi/internal/dltypes.h>

ggifunc_eventpoll	GGIeventpoll;
ggifunc_eventread	GGIeventread;
ggifunc_seteventmask	GGIseteventmask;
ggifunc_getmode		GGIgetmode;
ggifunc_setmode		GGIsetmode;
ggifunc_checkmode	GGIcheckmode;
ggifunc_setflags	GGIsetflags;
ggifunc_flush		GGIflush;
ggifunc_setdisplayframe	GGIsetdisplayframe;
ggifunc_setreadframe	GGIsetreadframe;
ggifunc_setwriteframe	GGIsetwriteframe;
ggifunc_mapcolor	GGImapcolor;
ggifunc_unmappixel	GGIunmappixel;
ggifunc_packcolors	GGIpackcolors;
ggifunc_unpackpixels	GGIunpackpixels;
ggifunc_setpalvec	GGIsetpalvec;
ggifunc_getpalvec	GGIgetpalvec;
ggifunc_getgamma	GGIgetgamma;
ggifunc_setgamma	GGIsetgamma;
ggifunc_setgammamap	GGIsetgammamap;
ggifunc_getgammamap	GGIgetgammamap;
ggifunc_setorigin	GGIsetorigin;
ggifunc_putc		GGIputc;
ggifunc_puts		GGIputs;
ggifunc_getcharsize	GGIgetcharsize;
ggifunc_fillscreen	GGIfillscreen;
ggifunc_drawpixel_nc	GGIdrawpixel_nc;
ggifunc_drawpixel	GGIdrawpixel;
ggifunc_putpixel_nc	GGIputpixel_nc;
ggifunc_putpixel	GGIputpixel;
ggifunc_getpixel	GGIgetpixel;
ggifunc_drawline	GGIdrawline;
ggifunc_drawhline_nc	GGIdrawhline_nc;
ggifunc_drawhline	GGIdrawhline;
ggifunc_puthline	GGIputhline;
ggifunc_gethline	GGIgethline;
ggifunc_drawvline_nc	GGIdrawvline_nc;
ggifunc_drawvline	GGIdrawvline;
ggifunc_putvline	GGIputvline;
ggifunc_getvline	GGIgetvline;
ggifunc_drawbox		GGIdrawbox;
ggifunc_putbox		GGIputbox;
ggifunc_getbox		GGIgetbox;
ggifunc_copybox		GGIcopybox;
ggifunc_crossblit	GGIcrossblit;
ggifunc_gcchanged	GGIgcchanged;
ggifunc_getapi		GGIgetapi;
ggifunc_kgicommand	GGIkgicommand;

#endif /* _GGI_INTERNAL_DLPROTOS_H_ */

