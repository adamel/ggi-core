#ifndef _ggi_internal_h_
#define _ggi_internal_h_

#define _BUILDING_LIBGGI

struct ggi_visual;
struct ggi_directbuffer;
typedef struct ggi_visual *ggi_visual_t;
typedef struct ggi_dlhandle *ggi_lib_id;
typedef struct ggi_directbuffer *ggi_directbuffer_t;

#include "debug.h"
#include "structs.h"

#ifdef _WIN32
#define CHAR_DIRDELIM '\\'
#define STRING_DIRDELIM "\\"
#else
#define CHAR_DIRDELIM '/'
#define STRING_DIRDELIM "/"
#endif

/* conf.c */

typedef struct ggi_string_list {
	const char *str;
	struct ggi_string_list *next;
} ggi_string_list;

typedef struct ggi_dlconfig {
	const char *name;
	const char *filename;
	ggi_string_list *version;
	struct ggi_dlconfig *next;
} ggi_dlconfig;

/* conf.c */
int         _ggiLoadConfig(const char *filename);
void        _ggiFreeConfig(void);
const char *_ggiMatchConfig(const char *name,const char *rev);

/* dl.c */
ggi_dlhandle *_ggiOpenDL(ggi_visual *vis,const char *driver,const char *args);
void _ggiCloseDL(ggi_visual *vis,ggi_uint types);

ggi_dlhandle *_ggiAddDL(ggi_visual *,const char *drv,const char *args,int type);
void _ggiRemoveDL(ggi_visual *,ggi_dlhandle_l **lib);

/* mode.c */
extern	ggi_mode _ggiDefaultMode;

int _ggiSetupMode(ggi_visual *vis);

/* stubs.c */
int _ggiDrawHLine(ggi_visual_t vis,int x,int y,int w);
int _ggiDrawVLine(ggi_visual_t vis,int x,int y,int h);
int _ggiDrawPixel(ggi_visual_t vis,int x,int y);
int _ggiSendKGICommand(ggi_visual_t vis,int cmd,void *arg);

/* visual.c */
void *_ggi_malloc(size_t siz);
void _ggiZapMode(ggi_visual *vis,ggi_uint types);

ggi_visual *_ggiNewVisual(void);
void _ggiDestroyVisual(ggi_visual *vis);

#define LIBGGI_EXT(vis,extid)	(vis->extlist[(extid)].private)

#define LIBGGI_FD(vis)   (vis->fd)
#define LIBGGI_GC(vis)   (vis->gc)
#define LIBGGI_GC_FGCOLOR(vis) (vis->gc->fg_color)
#define LIBGGI_GC_BGCOLOR(vis) (vis->gc->bg_color)
#define LIBGGI_EVQUEUE(vis) (vis->evqueue)
#define LIBGGI_EVMASK(vis) (vis->evmask)
#define LIBGGI_PRIVATE(vis) (vis->priv)
#define LIBGGI_DLHANDLE(vis) (vis->dlhandle)
#define LIBGGI_MODE(vis) (vis->info.mode)
#define LIBGGI_FLAGS(vis) (vis->info.flags)
#define LIBGGI_SELECT_FD(vis) (vis->info.select_fd)
#define LIBGGI_DB(vis)   (vis->info.db)

#define LIBGGI_FB_BPP(vis) (vis->info.fb.bpp)
#define LIBGGI_FB_BPC(vis) (vis->info.fb.bpc)
#define LIBGGI_FB_BPA(vis) (vis->info.fb.bpa)
#define LIBGGI_FB_LINEAR(vis) (vis->info.fb.linear)
#define LIBGGI_FB_LINEAR_SIZE(vis) (vis->info.fb.linear_size)
#define LIBGGI_FB_WIDTH(vis) (vis->info.fb.width)
#define LIBGGI_FB_HEIGHT(vis) (vis->info.fb.height)

#endif /* _ggi_internal_h_ */

