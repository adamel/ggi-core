#ifndef _GGI_H_
#define _GGI_H_

/*
 * (c) 1997 Andreas Beck	[becka@ggi-project.org]
 * (c) 1997 Jason McMullan	[jmcc@ggi-project.org]
 * (c) 1997 Steffen Seeger	[seeger@ggi-project.org]
 * ------------------------------------------------------------------------
 *
 *	This program is free software; you can redistribute it and/or modify
 *	it under the terms of the GNU Library General Public License as 
 *	published by the Free Software Foundation; either version 2, or 
 *	(at your option) any later version.
 * 
 *	This program is distributed in the hope that it will be useful,
 *	but WITHOUT ANY WARRANTY; without even the implied warranty of
 *	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *	GNU Library General Public License for more details.
 *
 *	You should have received a copy of the GNU Library General Public 
 *	License	along with this program; see the file COPYING.LGPL .  
 *	If not, write to the Free Software Foundation, 675 Mass Ave, 
 *	Cambridge, MA 02139, USA.
 *
 * ------------------------------------------------------------------------
 */


#include <sys/time.h>
#include <ggi/types.h>

#include <stdio.h>     /* need FILE for ggiFPrintMode */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/* Do we need double here? */
typedef double ggi_float;

#ifndef _BUILDING_LIBGGI
typedef void *ggi_visual_t;
typedef void *ggi_lib_id;
#else
typedef struct ggi_visual *ggi_visual_t;
typedef struct ggi_dlhandle *ggi_lib_id;
#endif
typedef int (*ggi_lib_func)(ggi_visual_t vis,...);

/*******************
 * DirectBuffer
 *******************/

/*	Pixel Attributes	*/
typedef enum ggi_pixel_attribute {

	paPrivate,		/* Don't touch				P */
	paApplication,		/* store what you want in here		A */
	paBackgroundIndex,	/* index of the color of the pixel	i */
	paForegroundIndex,	/* index of the color of the texture	T */
	paTextureIndex,		/* index of the texture			t */
	paBlink,		/* blink bit/frequency			B */
	paColor1,		/* intensity of color channel 1		r */
	paColor2,		/* intensity of color channel 2		g */
	paColor3,		/* intensity of color channel 3		b */
	paAlpha,		/* alpha value (all channels)		a */
	paAlpha1,		/* alpha value channel 1		1 */
	paAlpha2,		/* alpha value channel 2		2 */
	paAlpha3,		/* alpha value channel 3		3 */
	paZValue,		/* z-value				z */
	paStencil,		/* stencil buffer value			s */
	paBlendKey,		/* a key used for blending		*/
	paBlendLow1,		/* keying low value channel 1		*/
	paBlendHigh1,		/* keying high value channel 1		*/
	paBlendLow2,		/* keying low value channel 2		*/
	paBlendHigh2,		/* keying high value channel 2		*/
	paBlendLow3,		/* keying low value channel 3		*/
	paBlendHigh3,		/* keying high value channel 3		*/

	paLastPixelAttribute	/* the last defined, must(!) be less 32	*/

} ggi_pixel_attribute;

/* Common setups for pixel-linear-buffers. 
 * Values here are sp[bit-stride]a[acces/alignment widths][bitmasks]
 * Where bitmasks is a string lowbit->highbit,lowbyte->highbyte with the 
 * above letters.
 */
typedef enum ggi_common_plb_setup {

	spUncommon,	/* The layout is not near any defined standard */

	sp1a8lbl	=0x01000000,	/* Mono, low bit left */
	sp1a8hbl,			/* Mono, high bit left */

	sp2a8lpl	=0x02000000,	/* 2 bit, low pair left */
	sp2a8hpl,			/* 2 bit, high pair left */

	sp4a8lnl	=0x04000000,	/* 4 bit, low nibble left */
	sp4a8hnl,			/* 4 bit, high nibble left */

	sp8a8i8		=0x08000000,	/* 8 bit indexed */

	sp16a16r5g5b5A1	=0x10000000,	/* 15 bit BGR 5/5/5 native endian */
	sp16a16r5g5b5A1rev,		/* 15 bit BGR 5/5/5 reverse endian */
	sp16a16b5g5r5A1,		/* 15 bit RGB 5/5/5 native endian */
	sp16a16b5g5r5A1rev,		/* 15 bit RGB 5/5/5 reverse endian */

	sp16a16r5g6b5	=0x11000000,	/* 16 bit BGR 5/6/5 native endian */
	sp16a16r5g6b5rev,		/* 16 bit BGR 5/6/5 reverse endian */
	sp16a16b5g6r5,			/* 16 bit RGB 5/6/5 native endian */
	sp16a16b5g6r5rev,		/* 16 bit RGB 5/6/5 reverse endian */

	sp24a8b8g8r8	=0x18000000,	/* 24 bit BGR */
	sp24a8r8g8b8,			/* 24 bit RGB */

	sp32a32b8g8r8A8	=0x20000000,	/* 32 bit ARGB native endian */
	sp32a32b8g8r8A8rev,		/* 32 bit ARGB reverse endian */
	sp32a32r8g8b8A8,		/* 32 bit ABGR native endian */
	sp32a32r8g8b8A8rev,		/* 32 bit ABGR reverse endian */

	spLastSetup		/* the last defined */
} ggi_common_plb_setup;

typedef enum ggi_buffer_layout {

	blPixelLinearBuffer,

	blLastBufferLayout
} ggi_buffer_layout;

typedef struct ggi_pixelattributedesc {

	ggi_pixel_attribute
		 left_frame_last_attr;
	ggi_uint	*left_frame_attr_mask;

	ggi_pixel_attribute
		 right_frame_last_attr;
	ggi_uint	*right_frame_attr_mask;

} ggi_pixelattributedesc;

typedef struct ggi_pixellinearbuffer
{
	void	*read;		/* buffer address for reads	*/
	void	*write;		/* buffer address for writes	*/
	ggi_uint	page_size;	/* zero for true linear buffers	*/

	ggi_uint	access;		/* supported access widths	*/
	ggi_uint	align;		/* alignment requirements	*/
	ggi_uint	swap;		/* swapping requirements	*/

	uint32		write_mask;

	/*	buffer layout	*/
	ggi_uint	bpp;		/* bits per pixel		*/
	ggi_sint	stride;		/* pixels per row		*/
	ggi_coord	origin; /* application area origin	*/
	ggi_coord	size;	/* size of application area	*/

	char 	colorstring[17];	/* Define the meaning of the paColor? attributes. */

	/* Enumerator for often used modes for fast checks. */
	ggi_common_plb_setup	setup;	

	ggi_uint	numpad;		/* number of PADs */

	ggi_pixelattributedesc	pad[1];	/* allocate struct longer if necessary */

} ggi_pixellinearbuffer;

/* Annotation : known colorstrings are :
 *              - RGB
 *              - CMY
 *              - CMYK
 *              - K (greyscale)
 *		- I (indexed)
 *              - YUV
 *              - YCC
 */


typedef struct ggi_directbuffer
{
	/*	administrative. DONT TOUCH !	*/
	struct ggi_directbuffer	*next;

	void	*app_private;	/* Steffen : what are these for ? */
	void	*lib_private;
	void	*drv_private;

	/*	access info	*/
	ggi_buffer_layout	layout;

	/* The actual buffer info. Depends on layout. */
	union {
		ggi_pixellinearbuffer pixellinearbuffer;
	}			buffer;

} ggi_directbuffer;


#ifndef _BUILDING_LIBGGI
typedef void *ggi_directbuffer_t;
#else
typedef ggi_directbuffer *ggi_directbuffer_t;
#endif

/* DB management */
int  ggiDBGetBuffer(ggi_visual_t vis, ggi_directbuffer_t *buf);

ggi_buffer_layout ggiDBGetLayout(ggi_directbuffer_t buf);

ggi_pixellinearbuffer *ggiDBGetPLB   (ggi_directbuffer_t buf);

ggi_uint ggiDB_PLBAttributeMask(ggi_visual_t vis, ggi_pixellinearbuffer *buf,
			ggi_uint eye, ggi_uint frame,
			enum ggi_pixel_attribute attr);

/***********************************************************
 * Information that can be returned to user apps
 ***********************************************************/

/* 
 * Flags
 */

typedef ggi_uint ggi_flags;

/* SYNC/ASYNC mode. Draw instantly or when thw HW likes to. Default is sync */
#define GGIFLAG_ASYNC	0x0001


typedef struct ggi_info_fb {
	int	bpp;	/* Bits per pixel */
	int	bpc;	/* Bits for color per pixel */
	int	bpa;	/* Bits for alpha per pixel */
	ggi_uint	width;	/* Width in pixels */
	ggi_uint	height;	/* Height in pixels */
	void   *linear;		/* Linear framebuffer */
	ggi_uint	linear_size;	/* Size of framebuffer in bytes */
} ggi_info_fb;

typedef struct ggi_info {
	ggi_flags	 flags;
	ggi_mode	*mode;
	ggi_info_fb	 fb;
	ggi_directbuffer *db;
	int		 select_fd;
} ggi_info;

/***************************************************************
 * libGGI function definitions 
 ***************************************************************/

/* Enter and leave the library
 */ 
int  ggiInit(void);
int  ggiExit(void);
void ggiPanic(const char *format,...);

/* Open a new display - use display `NULL' for the current
 * virtual terminal
 */
ggi_visual_t ggiOpen(const char *display,...);
int          ggiClose(ggi_visual_t vis);

/* Get info 
 */
const ggi_info *ggiGetInfo(ggi_visual_t vis);
int             ggiSetFlags(ggi_visual_t vis,ggi_flags flags);
ggi_flags       ggiGetFlags(ggi_visual_t vis);
#define ggiUnsetFlags(vis,flags) ggiSetFlags((vis),ggiGetFlags(vis)&~(flags))

/* Library management
 */
ggi_lib_id   ggiLoadLibrary(ggi_visual_t vis,const char *name,const char *arg);
ggi_lib_func ggiGetLibraryFunc(ggi_visual_t vis,ggi_lib_id lib,ggi_uint funcid);

int	     ggiGetAPI        (ggi_visual_t vis, int num, char *apiname, char *arguments);

#define GGI_CHG_APILIST 0x00000001
int	     ggiIndicateChange(ggi_visual_t vis, int whatchanged);

int	     ggiUnloadLibrary(ggi_visual_t vis,ggi_lib_id lib);
ggi_lib_id   ggiFindLibrary(ggi_visual_t vis,const char *);

/* Mode management
 */

extern	ggi_mode ggiDefaultMode;

int	ggiSetMode(ggi_visual_t visual,ggi_mode *tm);
int	ggiGetMode(ggi_visual_t visual,ggi_mode *tm);
int	ggiCheckMode(ggi_visual_t visual,ggi_mode *tm);

int	ggiSetTextMode(ggi_visual_t visual,int cols,int rows,
					   int vcols,int vrows,
                                           int fontx,int fonty,
					   ggi_graphtype type);
int	ggiCheckTextMode(ggi_visual_t visual,int cols,int rows,
					     int vcols,int vrows,
                                             int fontx,int fonty,
					     ggi_graphtype type,
					     ggi_mode *suggested_mode,
					     ...);

int	ggiSetGraphMode(ggi_visual_t visual,int x,int y,
			int xv,int yv,ggi_graphtype type);
int	ggiCheckGraphMode(ggi_visual_t visual,int x,int y,
			  int xv,int yv,ggi_graphtype type,
			   ggi_mode *suggested_mode,...);
/*
 * Mode input/output
 */
int ggiPrintMode(ggi_mode *m);
int ggiSPrintMode(char * s, ggi_mode *m);
int ggiFPrintMode(FILE * s, ggi_mode *m);
/* print all members of the mode struct */

int ggiParseMode(const char * s, ggi_mode * m);
/* fill a mode struct from the text string s */

/*
 * Flush all pending operations to the display device
 */
int ggiFlush(ggi_visual_t visual);


/* Utility functions
 */

ggi_graphtype	ggiBPP2GT(int bpp);
int		ggiGT2BPP(ggi_graphtype graphtype);

/* Graphics context
 */
int ggiSetGCForeground(ggi_visual_t vis,ggi_pixel  color);
int ggiGetGCForeground(ggi_visual_t vis,ggi_pixel *color);
int ggiSetGCBackground(ggi_visual_t vis,ggi_pixel  color);
int ggiGetGCBackground(ggi_visual_t vis,ggi_pixel *color);
int ggiSetGCClipping(ggi_visual_t vis,int  left,int  top,int  right,int  bottom);
int ggiGetGCClipping(ggi_visual_t vis,int *left,int *top,int *right,int *bottom);

/* Color palette manipulation
 */
ggi_pixel ggiMapColor(ggi_visual_t vis,ggi_color *col);
int  ggiUnmapPixel(ggi_visual_t vis,ggi_pixel pixel,ggi_color *col);

int  ggiPackColors(ggi_visual_t vis,void *buf,ggi_color *cols,int len);
int  ggiUnpackPixels(ggi_visual_t vis,void *buf,ggi_color *cols,int len);

int  ggiSetPaletteVec(ggi_visual_t vis,int s,int len,ggi_color *cmap);
int  ggiGetPaletteVec(ggi_visual_t vis,int s,int len,ggi_color *cmap);

/* Gamma map manipulation
 */
int  ggiGetGamma(ggi_visual_t vis,ggi_float *r,ggi_float *g,ggi_float *b);
int  ggiSetGamma(ggi_visual_t vis,ggi_float r,ggi_float g,ggi_float b);

int  ggiGetGammaMap(ggi_visual_t vis,int s,int len,ggi_color *gammamap);
int  ggiSetGammaMap(ggi_visual_t vis,int s,int len,ggi_color *gammamap);

/* Set origin
 */
int ggiSetOrigin(ggi_visual_t vis,int x,int y);

/* Generic drawing routines 
 */
int ggiPutc(ggi_visual_t vis,int x,int y,char c);
int ggiPuts(ggi_visual_t vis,int x,int y,const char *str);

int ggiFillscreen(ggi_visual_t vis);

int ggiDrawPixel(ggi_visual_t vis,int x,int y);
int ggiPutPixel(ggi_visual_t vis,int x,int y,ggi_pixel pixel);
int ggiGetPixel(ggi_visual_t vis,int x,int y,ggi_pixel *pixel);

int ggiDrawLine(ggi_visual_t vis,int x,int y,int xe,int ye);
int ggiDrawHLine(ggi_visual_t vis,int x,int y,int w);
int ggiPutHLine(ggi_visual_t vis,int x,int y,int w,void *buf);
int ggiGetHLine(ggi_visual_t vis,int x,int y,int w,void *buf);

int ggiDrawVLine(ggi_visual_t vis,int x,int y,int h);
int ggiPutVLine(ggi_visual_t vis,int x,int y,int h,void *buf);
int ggiGetVLine(ggi_visual_t vis,int x,int y,int h,void *buf);

int ggiDrawBox(ggi_visual_t vis,int x,int y,int w,int h);
int ggiPutBox(ggi_visual_t vis,int x,int y,int w,int h,void *buf);
int ggiGetBox(ggi_visual_t vis,int x,int y,int w,int h,void *buf);
int ggiCopyBox(ggi_visual_t vis,int x,int y,int w,int h,int nx,int ny);
int ggiCrossBlit(ggi_visual_t src,int sx,int sy,int sw,int sh,
		 ggi_visual_t dst,int dx,int dy,int dw,int dh);

#if (defined(__sgi) || defined(__osf__) || defined(__hpux)) && !defined(__GNUC__)
#define inline
#endif

#if defined(__GNUC__)
#define inline __inline__
#endif

/* Event Handling */
ggi_event_mask ggiEventPoll(ggi_visual_t vis,ggi_event_mask mask,struct timeval *t);
int ggiEventRead(ggi_visual_t vis,ggi_event *ev,ggi_event_mask mask);
void ggiSetEventMask(ggi_visual_t vis, ggi_event_mask evm);
ggi_event_mask ggiGetEventMask(ggi_visual_t vis);

/* Convenience functions */
static inline int ggiKeyPoll(ggi_visual_t vis)
{
	struct timeval t={0,0};

	return (ggiEventPoll(vis, emKeyPress|emKeyRepeat, &t) != 0);
}

static inline int ggiKeyRead(ggi_visual_t vis)
{
	ggi_event ev;

	/* Block until we get a key. Note that modifier keys like shift
	 * and ctrl are ignored. Use ggiEventRead() directly if you need
	 * better keyboard handling than this.
	 */
	while ((ggiEventRead(vis, &ev, emKeyPress|emKeyRepeat) <= 0) ||
	       (GGI_KTYP(ev.key.sym) == GGI_KT_SHIFT) || 
	       (ev.key.sym == GGI_KEY_VOID)) {
	};

	return ev.key.sym;
}

#define ggiKbhit(vis) 	ggiKeyPoll(vis)
#define ggiGetc(vis)	ggiKeyRead(vis)

#if (defined(__sgi) || defined(__osf__) || defined(__hpux)) && !defined(__GNUC__)
#undef inline
#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _GGI_H_ */
