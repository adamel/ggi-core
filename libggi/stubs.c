/* 
 *  Graphics library for GGI. Mode management.
 *
 *  Copyright (C) 1997 Jason McMullan - jmcc@ggi-project.org
 *
 *  If you do any modifications, I would like you to send diffs to me
 *  to allow for collecting a more and more complete set of drivers and
 *  to improve existing ones.
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Library General Public
 *  License as published by the Free Software Foundation; either
 *  version 2 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Library General Public License for more details.
 *
 *  You should have received a copy of the GNU Library General Public
 *  License along with this library; if not, write to the Free
 *  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 * ---------------------------------------------------------------------
 *	
 *	$Log$
 *	Revision 1.19  1998/08/15 02:35:38  steve
 *	Added ggiGetPixelFormat() function
 *	
 *	Revision 1.18  1998/08/13 19:48:46  marcus
 *	Changed ggi_frame -> int
 *	
 *	Revision 1.17  1998/08/13 14:30:48  ajapted
 *	Two far-reaching changes:  1) Reworked non-clipping routines to have the
 *	suffix "_nc", and added a putpixel_nc to opdraw.  2) Updated some stuff
 *	(especially fbdev) to work with the new generic-color library.
 *	
 *	Revision 1.16  1998/08/13 01:56:04  marcus
 *	Added ggiGetSelectFD()
 *	
 *	Revision 1.15  1998/08/11 12:04:59  ajapted
 *	Overhauled the visual structure for [drw]_frame_num and [rw]_frame, and
 *	LIBGGI_CUR{READ,WRITE} handling.  Added support for ggi{Get,Set}
 *	{Display,Read,Write}Frame functions, but no target handles more than 1
 *	frame yet.  Added the ggiGetOrigin function to complement ggiSetOrigin.
 *	Added the internal function "seteventmask" which now gets passed on like
 *	"setflags" does.  Updated fbdev target to handle all the new changes and
 *	to implement the "ggiGetAPI" function.
 *	
 *	Revision 1.14  1998/08/10 01:49:47  marcus
 *	Continued adding the new DirectBuffer and pixelformat scheme.
 *	Changed email-addresses to @ggi-project.org ones
 *	Changed LIBGGI_* environment variables to GGI_*
 *	Removed LIBGGI_FB_LINEAR, added LIBGGI_CURREAD and LIBGGI_CURWRITE
 *	and made the default libs use those.
 *	Added _ggi_calloc() and _ggi_realloc()
 *	General cleanups
 *	
 *	Revision 1.13  1998/08/08 11:48:23  marcus
 *	Added new DirectBuffer scheme and ggi_pixelformat
 *	Removed all messing with ggi_gc from the generic driverlibs,
 *	 it should be done in the targets.
 *	Removed many static/global variables from driverlibs.
 *	Misc cleanups.
 *	Check libggi/TODO file for info about what still has to be done.
 *	
 *	Revision 1.12  1998/08/05 03:07:13  steve
 *	ggiSetFlags() are now passed onto targets; major mansync cleanups and fixes (possible to use multiple mansync visuals at once)
 *	
 *	Revision 1.11  1998/07/24 06:43:56  ajapted
 *	Added a check to ggiCrossBlit() s.t. it resorts to using ggiCopyBox() if
 *	source visual == dest visual.
 *	
 *	Revision 1.10  1998/07/22 08:22:10  ajapted
 *	Updated for ggiGetCharSize() change (removed the 'cell' from the name).
 *	
 *	Revision 1.9  1998/07/19 06:37:43  ajapted
 *	Major: Updated text handling according to the docs. This means that
 *	ggiPuts() doesn't do any wrap-around or handling of CR or LF. Also added
 *	the ggiGetCharCellSize() function as per the docs.
 *	
 *	Revision 1.8  1998/07/16 07:49:23  ajapted
 *	Minor: renamed ggiSendKGICommand with _ggiSendKGICommand, just to make
 *	it clear that it isn't an official part of the LibGGI API (internal only).
 *	
 *	Revision 1.7  1998/07/14 13:43:24  ajapted
 *	Minor: dropped the 'Vec' from ggi{Get,Set}Palette.
 *	
 *	Revision 1.6  1998/07/13 19:38:17  marcus
 *	Changed ggiDefaultMode to _ggiDefaultMode and made it a libggi internal.
 *	Did some effort to separate libggi internals from the API.
 *	
 *	Revision 1.5  1998/07/04 23:28:01  marcus
 *	Changed ggiSetInfoFlags to ggiSetFlags
 *	Added ggiGetFlags
 *	Added ggiUnsetFlags macro
 *	Removed GGIFLAG_SYNC, use ggiUnsetFlags(vis, GGIFLAG_ASYNC) instead.
 *	
 *	Revision 1.4  1998/06/21 18:47:35  becka
 *	slight changes.
 *	
 *	Revision 1.3  1998/06/19 18:51:27  marcus
 *	Changed all the VIS_* macros to LIBGGI_*
 *	
 *	Revision 1.2  1998/06/07 16:08:40  jmcc
 *	Major: Initial add of EvStack & KGI drivers
 *	
 *	Revision 1.1.1.1  1998/06/06 21:11:46  ggidcvs
 *	Degas initial checkin
 *	
 *	Revision 1.1.1.1  1998/06/06 20:31:04  ggiscvs
 *	Degas initial checkin
 *
 *	Revision 1.2  1998/06/06 16:08:38  cvsggi
 *	Extension scheme.
 *
 *	Revision 1.1.1.1  1998/06/04 06:11:49  cvsggi
 *	Initial Degas checkin
 *
 *	Revision 1.15  1998/02/26 02:17:28  msundberg
 *	Added ggiGetRayPos() ggiWaitRayPos() ggiBPP2GT() and ggiGT2BPP()
 *	
 *	Revision 1.14  1998/01/30 02:09:06  becka
 *	Clipping and fast linedrawing ...
 *	
 *	Revision 1.13  1998/01/29 23:29:44  becka
 *	circle removed. A few minor "warning" fixes.
 *	
 *	Revision 1.12  1998/01/26 17:18:41  becka
 *	slight changes. Frame for ggi_pixel<->native conversion.
 *	
 *	Revision 1.11  1998/01/24 14:57:39  becka
 *	LibGGI updates ...
 *	
 *	Revision 1.10  1998/01/23 13:44:58  becka
 *	New Lib minor. Final break-all sanity fixes.
 *	
 *	Revision 1.9  1997/12/18 20:39:49  becka
 *	Updated a few things ...
 *	
 *	Revision 1.8  1997/12/14 21:56:35  becka
 *	uint/sint namespace fixed ... please test ...
 *	
 *	Revision 1.7  1997/12/07 16:27:57  becka
 *	LibGGI extension fixes
 *	
 *	Revision 1.6  1997/11/15 01:13:20  willie
 *	Changed GPL to LGPL License
 *	
 *	Revision 1.5  1997/11/03 15:12:01  becka
 *	added keyboard.h, made ASYNC work.
 *	
 *	Revision 1.4  1997/10/26 23:46:22  becka
 *	Restructured default visuals.
 *	Added some X keysyms
 *	Added some cards
 *	
 *	Revision 1.3  1997/10/17 22:24:41  becka
 *	Preliminary DirectBuffer support.
 *	
 *	Revision 1.2  1997/10/15 22:09:30  becka
 *	Added ggiCrossBlit. FIX and OPTIMIZE this.
 *	
 *	Revision 1.1  1997/10/12 04:53:42  tfries
 *	new subdir
 *	
 *	Revision 1.7  1997/07/14 06:28:14  ezrec
 *	Major: Revamped a lot of stuff, all old binaries no longer work,
 *	       added ggiGetInfo, ggiLoadLibrary, ggiGetLibraryFunc,
 *	       `macroized' access to the ggi_visual struct for libraries.
 *	
 *	Revision 1.6  1997/06/24 14:15:56  ezrec
 *	Minor: fixed setsplit <-> setsplitline bugaboo
 *
 *	Revision 1.5  1997/06/23 05:07:55  ezrec
 *	Major:  Moved all the `device independant' functions (bresenham draw line,
 *		circle, etc) to a `stubs' lib. Also, created a more `kernel esque'
 *		demo/.evstack that uses libGGI for all I/O.
 *
 *	Revision 1.4  1997/05/16 05:12:13  ezrec
 *	Major: Event support, and updated ggilib shim. Xggi 0.0.8 binaries should
 *		work now, with a minor caveat on mouse buttons..
 *
 *	Revision 1.3  1997/04/17 05:08:13  ezrec
 *	Major: 	New ggiOpen() semantics ie ggiOpen("display-KGI:/dev/graph3",NULL)
 *		First attempt at linear_1 frame buffer
 *		Moved thread support `to the side'
 *		Added DPRINT() support
 *		Added display-KGI driver
 *
 *	Revision 1.2  1997/03/25 04:54:15  ezrec
 *	Major: libggi now handles libggi.conf files, IBM vga driver suggests
 *	      default ioctl RAMDAC DLL, default ioctl RAMDAC DLL support,
 *	      -Wall added to the libggi-dynamic Makefiles.
 *
 *	Revision 1.1  1997/03/23 08:27:40  ezrec
 *	Major: libggi-dynamic now uses `stubs' instead of #defines so that
 *	       new versions of the library won't break old ones...
 *
 *
 * ---------------------------------------------------------------------
 */
#include <string.h>
#include "internal.h"

#undef putc

/************** Mode info ****************/

int
ggiGetSelectFD(ggi_visual *vis)
{
	return vis->select_fd;
}

int ggiSetFlags(ggi_visual *vis,ggi_flags flags)
{  
	return vis->opdisplay->setflags(vis,flags);
}
ggi_flags ggiGetFlags(ggi_visual *vis)
{  
	return LIBGGI_FLAGS(vis);
}

const ggi_pixelformat *ggiGetPixelFormat(ggi_visual *vis)
{
	return LIBGGI_PIXFMT(vis);
}

/*************** Lib management ***********************/

#if 1 /* Is this is the old extension mechanism ? */
ggi_lib_id ggiLoadLibrary(ggi_visual *vis,const char *name,const char *args)
{ return (ggi_lib_id)_ggiAddDL(vis,name,args,GGI_DLTYPE_EXTENSION); }

ggi_lib_func ggiGetLibraryFunc(ggi_visual *vis,ggi_lib_id id,ggi_uint func)
{ if (((ggi_dlhandle *)id)->privfunc == NULL)
	return NULL;
   else return (ggi_lib_func)((ggi_dlhandle *)id)->privfunc(vis,func); }

int ggiUnloadLibrary(ggi_visual *vis,ggi_lib_id lib)
{ if (lib) {lib->use=0;_ggiRemoveDL(vis,&vis->extlib);} return 0;}

ggi_lib_id ggiFindLibrary(ggi_visual *vis,const char * name)
{
	ggi_dlhandle_l *tmp=vis->extlib;
	while (tmp && strcmp(tmp->handle->name,name)) tmp=tmp->next; 
	if (tmp) return (ggi_lib_id) tmp->handle; else return NULL;	
}
#endif

int        ggiGetAPI(ggi_visual_t vis, int num, char *apiname, char *arguments)
{
	return vis->opdisplay->getapi(vis,num,apiname,arguments);
}

/*************** Display management *******************/

/* Flush _all_ pending accel commands, and ready the visual for software 
 * drawing
 */
int ggiFlush(ggi_visual *vis)
{  return vis->opdisplay->flush(vis); }

/* Directly call a KGI command. DONT DO THAT IN NORMAL PROGRAMS !
 */
int _ggiSendKGICommand(ggi_visual *vis,int cmd,void *arg)
{  return vis->opdisplay->kgicommand(vis,cmd,arg); }

/* Palette, colors, etc...
 */
int ggiSetPalette(ggi_visual *vis,int s,int len,ggi_color *cmap)
{ return vis->opcolor->setpalvec(vis,s,len,cmap); }

int ggiGetPalette(ggi_visual *vis,int s,int len,ggi_color *cmap)
{ return vis->opcolor->getpalvec(vis,s,len,cmap); }

ggi_pixel ggiMapColor(ggi_visual *vis,ggi_color *col)
{ return vis->opcolor->mapcolor(vis,col); }

int ggiUnmapPixel(ggi_visual *vis,ggi_pixel pixel,ggi_color *col)
{ return vis->opcolor->unmappixel(vis,pixel,col); }

int ggiPackColors(ggi_visual *vis,void *buf,ggi_color *cols,int len)
{ return vis->opcolor->packcolors(vis,buf,cols,len); }

int ggiUnpackPixels(ggi_visual *vis,void *buf,ggi_color *cols,int len)
{ return vis->opcolor->unpackpixels(vis,buf,cols,len); }


/* Gamma mapping ...
 */

int  ggiGetGamma(ggi_visual_t vis,ggi_float *r,ggi_float *g,ggi_float *b)
{ return vis->opcolor->getgamma(vis,r,g,b); }

int  ggiSetGamma(ggi_visual_t vis,ggi_float  r,ggi_float  g,ggi_float  b)
{ return vis->opcolor->setgamma(vis,r,g,b); }

int  ggiGetGammaMap(ggi_visual_t vis,int s,int len,ggi_color *gammamap)
{ return vis->opcolor->getgammamap(vis,s,len,gammamap); }

int  ggiSetGammaMap(ggi_visual_t vis,int s,int len,ggi_color *gammamap)
{ return vis->opcolor->setgammamap(vis,s,len,gammamap); }


/* Origin
 */
int ggiSetOrigin(ggi_visual *vis,int x,int y)
{ return vis->opdraw->setorigin(vis,x,y); }

int ggiGetOrigin(ggi_visual *vis,int *x, int *y)
{ *x = vis->origin_x; *y = vis->origin_y; return 0; }


/* Generic drawing routines 
 */
int ggiPutc(ggi_visual *vis,int x,int y,char c)
{ return vis->opdraw->putc(vis,x,y,c); }

int ggiPuts(ggi_visual *vis,int x,int y,const char *str)
{ return vis->opdraw->puts(vis,x,y,str); }

int ggiGetCharSize(ggi_visual *vis, int *width, int *height)
{ return vis->opdraw->getcharsize(vis, width, height); }


int ggiFillscreen(ggi_visual *vis)
{ return vis->opdraw->fillscreen(vis); }


int ggiDrawPixelNC(ggi_visual *vis,int x,int y)
{ return vis->opdraw->drawpixel_nc(vis,x,y); }

int ggiDrawPixel(ggi_visual *vis,int x,int y)
{ return vis->opdraw->drawpixel(vis,x,y); }

int ggiPutPixelNC(ggi_visual *vis,int x,int y,ggi_pixel col)
{ return vis->opdraw->putpixel_nc(vis,x,y,col); }

int ggiPutPixel(ggi_visual *vis,int x,int y,ggi_pixel col)
{ return vis->opdraw->putpixel(vis,x,y,col); }

int ggiGetPixel(ggi_visual *vis,int x,int y,ggi_pixel *col)
{ return vis->opdraw->getpixel(vis,x,y,col); }



int ggiDrawLine(ggi_visual *vis,int x,int y,int xe,int ye)
{ return vis->opdraw->drawline(vis,x,y,xe,ye); }

int ggiDrawHLineNC(ggi_visual *vis,int x,int y,int w)
{ return vis->opdraw->drawhline_nc(vis,x,y,w); }

int ggiDrawHLine(ggi_visual *vis,int x,int y,int w)
{ return vis->opdraw->drawhline(vis,x,y,w); }

int ggiPutHLine(ggi_visual *vis,int x,int y,int w,void *buf)
{ return vis->opdraw->puthline(vis,x,y,w,buf); }

int ggiGetHLine(ggi_visual *vis,int x,int y,int w,void *buf)
{ return vis->opdraw->gethline(vis,x,y,w,buf); }


int ggiDrawVLineNC(ggi_visual *vis,int x,int y,int h)
{ return vis->opdraw->drawvline_nc(vis,x,y,h); }

int ggiDrawVLine(ggi_visual *vis,int x,int y,int h)
{ return vis->opdraw->drawvline(vis,x,y,h); }

int ggiPutVLine(ggi_visual *vis,int x,int y,int h,void *buf)
{ return vis->opdraw->putvline(vis,x,y,h,buf); }

int ggiGetVLine(ggi_visual *vis,int x,int y,int h,void *buf)
{ return vis->opdraw->getvline(vis,x,y,h,buf); }


int ggiDrawBox(ggi_visual *vis,int x,int y,int w,int h)
{ return vis->opdraw->drawbox(vis,x,y,w,h); }

int ggiPutBox(ggi_visual *vis,int x,int y,int w,int h,void *buf)
{ return vis->opdraw->putbox(vis,x,y,w,h,buf); }

int ggiGetBox(ggi_visual *vis,int x,int y,int w,int h,void *buf)
{ return vis->opdraw->getbox(vis,x,y,w,h,buf); }


int ggiCopyBox(ggi_visual *vis,int x,int y,int w,int h,int nx,int ny)
{ return vis->opdraw->copybox(vis,x,y,w,h,nx,ny); }

int ggiCrossBlit(ggi_visual *src,int sx,int sy,int w,int h,
		 ggi_visual *dst,int dx,int dy)
{ if (src==dst)
     return dst->opdraw->copybox(dst,sx,sy,w,h,dx,dy);
  /* Note: We use dst to map the request to, as it will normally be
     the "smarter" device. */
  return dst->opdraw->crossblit(src,sx,sy,w,h,dst,dx,dy); }


/* Frames
 */

int ggiSetDisplayFrame(ggi_visual_t vis, int frameno)
{ return vis->opdraw->setdisplayframe(vis, frameno); }

int ggiSetReadFrame(ggi_visual_t vis, int frameno)
{ return vis->opdraw->setreadframe(vis, frameno); }

int ggiSetWriteFrame(ggi_visual_t vis, int frameno)
{ return vis->opdraw->setwriteframe(vis, frameno); }

int ggiGetDisplayFrame(ggi_visual_t vis)
{ return vis->d_frame_num; }

int ggiGetReadFrame(ggi_visual_t vis)
{ return vis->r_frame_num; }

int ggiGetWriteFrame(ggi_visual_t vis)
{ return vis->w_frame_num; }

