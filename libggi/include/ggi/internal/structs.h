/* Internal, non user-visible structures in libggi-dynamic
 */

#ifndef _GGI_INTERNAL_STRUCTS_H
#define _GGI_INTERNAL_STRUCTS_H

#include <ggi/types.h>
#include <ggi/ggi_ext.h>

#define GGI_VERSION_DLL	2

/* Create a OP version number from the revision
 * (ABI compatability) and number of functions
 */
#define	GGI_VERSION_MK(num_funcs)	((GGI_VERSION_DLL<<16)|num_funcs)
#define GGI_VERSION_REV(vers)		(((unsigned int)vers)>>16)
#define GGI_VERSION_FUNCS(vers)		((vers) & 0xFFFF)

#define GGI_GCCHANGED_FG	(1<<0)
#define GGI_GCCHANGED_BG	(1<<1)
#define GGI_GCCHANGED_CLIP	(1<<2)

/* Stuff to support threads

   This stuff is almost perfect (providing that the libraries use it), but
   the last vexing problem is that mansync must still be locked even without
   USE_THREADS.  It gets really ugly if you try to make mansync-specific
   locking, because code from mansync targets are shared with non-mansync
   targets.  Do we get rid of the non-multi-threading option entirely (not
   nice), or do integer locking for _everything_ even when multi-threading
   is disabled?  Sigh... (-steve)
*/
#ifdef USE_THREADS

#include <pthread.h>

typedef pthread_mutex_t * ggi_mutex;

#define _ggiLockInit(vis) \
	do {	(vis)->mutex=_ggi_malloc(sizeof(pthread_mutex_t)); \
		pthread_mutex_init((vis)->mutex, NULL); \
	} while (0)

#define _ggiLockDestroy(vis) \
	do {	pthread_mutex_destroy((vis)->mutex); \
		free((vis)->mutex); (vis)->mutex=NULL; \
	} while (0)

#define _ggiLock(vis)	pthread_mutex_lock((vis)->mutex)
#define _ggiUnlock(vis)	pthread_mutex_unlock((vis)->mutex)

/* Returns non-zero if failed to lock. */
#define _ggiTryLock(vis) pthread_mutex_trylock((vis)->mutex)

#else	/* !defined(USE_THREADS) */

typedef void * ggi_mutex;

#define _ggiLockInit(vis)	do { (vis)->mutex=NULL; } while (0)
#define _ggiLockDestroy(vis)
#define _ggiLock(vis)
#define _ggiUnlock(vis)
#define _ggiTryLock(vis)	(0)

#endif /* USE_THREADS */


struct ggi_visual;

typedef struct ggi_dlhandle {
	void   *handle;
	char   *name;
	int	use;
	int 	type;
	struct ggi_visual *visual;
	int	(*init)(struct ggi_visual *vis,const char *args);
	int	(*cleanup)(struct ggi_visual *vis);
	ggi_lib_func (*privfunc)(struct ggi_visual *vis,ggi_uint funcid);
} ggi_dlhandle;

typedef struct ggi_dlhandle_l {
	struct ggi_dlhandle *handle;
	struct ggi_dlhandle_l *next;
} ggi_dlhandle_l;

typedef struct ggi_extension {
	char name[32];
	int id;
	int initcount;
	int size;
	int (*paramchange)(ggi_visual_t,int whatchanged);
	struct ggi_extension *next,*prev;
} ggi_extension;

typedef struct {
	int   attachcount;
	void *private;
} ggi_extlist;

/* Direct Buffer stuff */
typedef struct {
	int			num;
	ggi_directbuffer	**bufs;
	int			first_targetbuf, last_targetbuf;
} ggi_db_list;

/* Increment the version number every time you add 
 * new features.
 */
#define GGI_VERSION_VISUAL	GGI_VERSION_MK(1)
typedef struct ggi_visual {
	unsigned int      version;
	ggi_mutex	  mutex;	/* Lock when changing.. */
	struct ggi_visual *next;	/* Next one in the list... */

	/* Operation structs [4/10] */
	struct ggi_visual_opdisplay *opdisplay;	/* Display open/mode setting */
	struct ggi_visual_opcolor   *opcolor;	/* Color & Palette Ops */
	struct ggi_visual_opdraw    *opdraw;	/* Drawing operations */
	struct ggi_visual_opgc      *opgc;	/* GC operations */

	void	*opdummy[6];		/* For future expansion */

	/* Extension stuff [4/10] */
	int		size;		/* Size of all extensions */
	ggi_extid	numknownext;
	ggi_dlhandle_l	*extlib;	/* Dynamic libs from extensions */
	ggi_extlist	*extlist;	/* Pointer to array of private data */

	void	*extdummy[6];		/* For future expansion */

	/* Miscellaneous data items [26/40] */
	ggi_flags	flags;	/* Flags */
	int		fd;	/* File descriptor of device/fifo/file */
	int		select_fd;/* Filedescriptor that apps can 
				     select() on */
	ggi_event_mask	evmask;

	ggi_mode	*mode;		/* Current mode */
	ggi_pixelformat	*pixfmt;	/* Format of the pixels */
	ggi_gc		*gc;		/* Graphics context */
	ggi_db_list	*app_dbs;	/* List of public DBs */
	ggi_db_list	*priv_dbs;	/* List of private DBs */
	void		*evqueue;	/* Event queue */
	ggi_dlhandle_l	*dlhandle;	/* Handles to dynamic libs */

	void		*targetpriv;	/* Target private data */
	void		*helperpriv;	/* Helper private data */
	void		*genericpriv;	/* Generic library private data */
	void		*hwdrvpriv;	/* HW-driver private data */
	void		*colorpriv;	/* Color library private data */

	int 		d_frame_num;	/* Current display frame */
	int		r_frame_num;	/* Current read frame */
	int		w_frame_num;	/* Current write frame */
	int		origin_x;	/* Current origin */
	int		origin_y;

	/* Quick access pointers for the linear-* libraries */
	ggi_directbuffer *r_frame;
	ggi_directbuffer *w_frame;

	ggi_color	*palette;	/* Current palette */
	ggi_float	gamma_red;	/* Current gamma settings */
	ggi_float	gamma_green;
	ggi_float	gamma_blue;

	void	*miscdummy[14];		/* For future expansion */
} ggi_visual;

#define GGI_DL_ERROR		0x80000000
#define GGI_DL_OPDISPLAY	0x00000001
#define GGI_DL_OPCOLOR		0x00000002
#define GGI_DL_OPDRAW		0x00000004
#define GGI_DL_EXTENSION	0x00000008
#define GGI_DL_OPGC		0x00000010
#define GGI_DLTYPE_INTERNAL 	0x01
#define GGI_DLTYPE_EXTENSION	0x02
#define GGI_DLTYPE_GLOBAL	0x04	/* Resolve library's exported symbols */

	/* int  GGIdlinit(ggi_visual *vis,const char *arg) 
	 *  Returns the mask of the `vis->op*' types it modified,
	 * or GGI_DL_ERROR|errorcode if error 
	 */
#define GGI_DLINIT_SYM	"GGIdlinit"	
	/* void GGIdlcleanup(ggi_visual *vis) */
#define GGI_DLCLEANUP_SYM "GGIdlcleanup"	
	/* int (*)(...) GGIdlprivfunc(ggi_visual *vis,ggi_uint funcid) */
#define GGI_DLPRIVFUNC_SYM "GGIdlprivfunc"

/* Display and mode setting management
 * Increment the version number every time you change/add a function.
 */
#define GGI_VERSION_VISUAL_OPDISPLAY GGI_VERSION_MK(1)
#define GGI_OPDISPLAY_NUMFUNCS 20
struct ggi_visual_opdisplay {
	unsigned int	version;
	ggi_dlhandle_l 	*dlhandle;

	void		*dummy;	/* For future expansion */
	void		*null;	/* Start of functions */

/*------- Section: Misc management (4/10 slots) -------------*/
	/* Flush all pending accel events */
	int (*flush)(ggi_visual *vis);
	/* Send a KGI command if possible */
	int (*kgicommand)(ggi_visual *vis,int cmd,void *args);
	/* Get current list of active APIs */
	int (*getapi)(ggi_visual *vis,int num, char *apiname, char *arguments);
	/* Set various flags for visual, e.g. ASYNC mode */
	int (*setflags)(ggi_visual *vis,ggi_flags flags);

	void	*dummy_miscman[6];	/* Place holder */

/*------- Section: Mode management (3/5 slots) -------------*/
	/* Get the display mode */
	int (*getmode)(ggi_visual *vis,ggi_mode *tm);
	/* Check the display mode */
	int (*checkmode)(ggi_visual *vis,ggi_mode *tm);
	/* Set the display mode */
	int (*setmode)(ggi_visual *vis,ggi_mode *tm);

	void	*dummy_mode[2];	/* Place holder */

/*------- Section: Event management (3/5 slots) ------------*/
	/* Poll for events */
	ggi_event_mask (*eventpoll)(ggi_visual *vis,
				    ggi_event_mask mask, 
				    struct timeval *timeout);
	/* Read a single event */
	int (*eventread)(ggi_visual *vis, ggi_event *ev, ggi_event_mask mask);
	/* Set the event mask */
	int (*seteventmask)(ggi_visual *vis, ggi_event_mask mask);

	void	*dummy_event[2];/* Place holder */

};

/* Color and palette management
 * Increment the version number every time you change/add a function.
 */
#define GGI_VERSION_VISUAL_OPCOLOR GGI_VERSION_MK(1)
#define GGI_OPCOLOR_NUMFUNCS 20
struct ggi_visual_opcolor {
	unsigned int	version;
	ggi_dlhandle_l 	*dlhandle;

	void		*dummy;	/* For future expansion */
	void		*null;	/* Start of functions */

/*------- Section: Color (6/10 slots) -------------*/
	/* Map a color into a ggi_pixel - used for the drawinfo structure */	
	ggi_pixel (*mapcolor)(ggi_visual *vis,ggi_color *color);

	/* Map a ggi_pixel into a color */	
	int (*unmappixel)(ggi_visual *vis,ggi_pixel pixel,ggi_color *color);

	/* Pack a len size array of ggi_color into buffer - use getbpp! */
	int (*packcolors)(ggi_visual *vis,void *buf,ggi_color *cols,int len);

	/* Unpack an array of pixels into an array of colors */
	int (*unpackpixels)(ggi_visual *vis,void *buf,ggi_color *cols,int len);

	/* Set palette */
	int (*setpalvec)(ggi_visual *vis,int start,int len,ggi_color *colormap);

	/* Get palette */
	int (*getpalvec)(ggi_visual *vis,int start,int len,ggi_color *colormap);

	void	*dummy_color[4];	/* Place holder */

/*------- Section: Gamma (4/10 slots) -------------*/
	/* Get the gamma value */
	int (*getgamma)(ggi_visual *vis,ggi_float *gamma_red,
			ggi_float *gamma_green,
			ggi_float *gamma_blue);
	/* Set the gamma value */
	int (*setgamma)(ggi_visual *vis,ggi_float gamma_red,
			ggi_float gamma_green,
			ggi_float gamma_blue);
	/* Get the gamma map explicitly */
	int (*getgammamap)(ggi_visual *vis,int start,int len,ggi_color *map);

	/* Set the gamma map explicitly */
	int (*setgammamap)(ggi_visual *vis,int start,int len,ggi_color *map);

	void	*dummy_gamma[6];	/* Place holder */
};


/* Drawing functions
 * Increment the version number every time you change/add a function.
 */
#define GGI_VERSION_VISUAL_OPDRAW	GGI_VERSION_MK(1)
#define GGI_OPDRAW_NUMFUNCS 55
struct ggi_visual_opdraw {
	unsigned int	version;
	ggi_dlhandle_l 	*dlhandle;

	void		*dummy;	/* For future expansion */
	void		*null;	/* Start of functions */

/*------- Section: Framebuffer (4/10 slots) -------------*/
	int (*setorigin)(ggi_visual *vis,int x,int y);	

	int (*setdisplayframe)(ggi_visual *vis, int num);
	int (*setreadframe)(ggi_visual *vis, int num);
	int (*setwriteframe)(ggi_visual *vis, int num);

	void	*dummy_fb[6];		/* Place holders */

/*------- Section: Misc graphics (4/10 slots) -------------*/
	int (*fillscreen)(ggi_visual *vis);

	int (*putc)(ggi_visual *vis,int x,int y,char c);
	int (*puts)(ggi_visual *vis,int x,int y,const char *string);
	int (*getcharsize)(ggi_visual *vis,int *width,int *height);

	void	*dummy_misc[6];		/* Place holders */

/*------- Section: Pixel graphics (5/10 slots) -------------*/
	int (*drawpixel)(ggi_visual *vis,int x,int y);
	int (*putpixel)(ggi_visual *vis,int x,int y,ggi_pixel pixel);
	int (*getpixel)(ggi_visual *vis,int x,int y,ggi_pixel *pixel);

	int (*drawpixel_nc)(ggi_visual *vis,int x,int y);
	int (*putpixel_nc)(ggi_visual *vis,int x,int y,ggi_pixel pixel);

	void	*dummy_pixel[5];	/* Place holders */

/*------- Section: Simple Line graphics (9/15 slots) -------------*/
	int (*drawline)(ggi_visual *vis,int xs,int ys,int xe,int ye);

	int (*drawhline)(ggi_visual *vis,int x,int y,int width);
	int (*puthline)(ggi_visual *vis,int x,int y,int width,void *buffer);
	int (*gethline)(ggi_visual *vis,int x,int y,int width,void *buffer);

	int (*drawvline)(ggi_visual *vis,int x,int y,int width);
	int (*putvline)(ggi_visual *vis,int x,int y,int width,void *buffer);
	int (*getvline)(ggi_visual *vis,int x,int y,int width,void *buffer);

  	int (*drawhline_nc)(ggi_visual *vis,int x,int y,int width);
	int (*drawvline_nc)(ggi_visual *vis,int x,int y,int width);

	void	*dummy_line[6];		/* Place holders */

/*------- Section: Box blitting (5/10 slots) -------------*/
	int (*drawbox)(ggi_visual *vis,int x,int w,int width,int height);
	int (*putbox)(ggi_visual *vis,int x,int y,int width,int height,void *buffer);
	int (*getbox)(ggi_visual *vis,int x,int y,int width,int height,void *buffer);
	int (*copybox)(ggi_visual *vis,int x,int y,int width,int height,int newx,int newy);
	int (*crossblit)(ggi_visual *src,int sx,int sy,int w,int h,
			 ggi_visual *dst,int dx,int dy);

	void	*dummy_blit[5];		/* Place holders */
};

/* GC operation
 * Increment the version number every time you change/add a function.
 */
#define GGI_VERSION_VISUAL_OPGC	GGI_VERSION_MK(1)
#define GGI_OPGC_NUMFUNCS 5
struct ggi_visual_opgc {
	unsigned int	version;
	ggi_dlhandle_l 	*dlhandle;

	void		*dummy;	/* For future expansion */
	void		*null;	/* Start of functions */

/*------- Section: Misc (1/5 slots) -------------*/
	/* Report gc changes */
	void (*gcchanged)(ggi_visual *vis,int mask);

	void  *dummy_gc[4];		/* Place holders */
};

/* Don't know if that is a good place ... but making it a file of its own
 * seems like overkill. Andy.
 */

typedef enum { 
	GGI_DB_STD_WEIRD=0,

	GGI_DB_STD_1a8lbl=0x01000000,		/* Mono, low bit left */
	GGI_DB_STD_1a8hbl,			/* Mono, high bit left */

	GGI_DB_STD_2a8lpl=0x02000000,		/* 2 bit, low pair left */
	GGI_DB_STD_2a8hpl,			/* 2 bit, high pair left */

	GGI_DB_STD_4a8lnl=0x04000000,		/* 4 bit, low nibble left */
	GGI_DB_STD_4a8hnl,			/* 4 bit, high nibble left */

	GGI_DB_STD_8a8i8=0x08000000,		/* 8 bit indexed */

	GGI_DB_STD_16a16r5g5b5A1=0x10000000,	/* 15 bit BGR 5/5/5 native endian */
	GGI_DB_STD_16a16r5g5b5A1rev,		/* 15 bit BGR 5/5/5 reverse endian */
	GGI_DB_STD_16a16b5g5r5A1,		/* 15 bit RGB 5/5/5 native endian */
	GGI_DB_STD_16a16b5g5r5A1rev,		/* 15 bit RGB 5/5/5 reverse endian */

	GGI_DB_STD_16a16r5g6b5=0x11000000,	/* 16 bit BGR 5/6/5 native endian */
	GGI_DB_STD_16a16r5g6b5rev,		/* 16 bit BGR 5/6/5 reverse endian */
	GGI_DB_STD_16a16b5g6r5,			/* 16 bit RGB 5/6/5 native endian */
	GGI_DB_STD_16a16b5g6r5rev,		/* 16 bit RGB 5/6/5 reverse endian */

	GGI_DB_STD_24a8b8g8r8=0x18000000,	/* 24 bit BGR */
	GGI_DB_STD_24a8r8g8b8,			/* 24 bit RGB */

	GGI_DB_STD_32a32b8g8r8A8=0x20000000,	/* 32 bit ARGB native endian */
	GGI_DB_STD_sp32a32b8g8r8A8rev,		/* 32 bit ARGB reverse endian */
	GGI_DB_STD_32a32r8g8b8A8,		/* 32 bit ABGR native endian */
	GGI_DB_STD_32a32r8g8b8A8rev,		/* 32 bit ABGR reverse endian */
	
	GGI_DB_STD_last	/* Just to have a special entry to avoid the common
			   ,-at-end warning after changes :-) */
} ggi_db_stdformat;

#endif /* _GGI_INTERNAL_STRUCTS_H */
