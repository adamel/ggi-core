#ifndef _ggi_internal_h_
#define _ggi_internal_h_

#define _BUILDING_LIBGGI

struct ggi_visual;
struct ggi_directbuffer;
typedef struct ggi_visual *ggi_visual_t;
typedef struct ggi_dlhandle *ggi_lib_id;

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

/* db.c */
ggi_directbuffer *_ggi_db_get_new(void);
int _ggi_db_add_buffer(ggi_db_list *dbl, ggi_directbuffer *buf);
int _ggi_db_del_buffer(ggi_db_list *dbl, int idx);
int _ggi_db_move_buffer(ggi_db_list *dst, ggi_db_list *src, int idx);
ggi_directbuffer *_ggi_db_find_frame(ggi_visual *vis, int frameno);

/* dl.c */
ggi_dlhandle *_ggiOpenDL(ggi_visual *vis,const char *driver,const char *args);
void _ggiCloseDL(ggi_visual *vis,ggi_uint types);

ggi_dlhandle *_ggiAddDL(ggi_visual *,const char *drv,const char *args,int type);
void _ggiRemoveDL(ggi_visual *,ggi_dlhandle_l **lib);

/* mode.c */
extern	ggi_mode _ggiDefaultMode;

/* stubs.c */
int ggiPutPixelNC(ggi_visual_t vis,int x,int y,ggi_pixel p);
int ggiDrawPixelNC(ggi_visual_t vis,int x,int y);
int ggiDrawHLineNC(ggi_visual_t vis,int x,int y,int w);
int ggiDrawVLineNC(ggi_visual_t vis,int x,int y,int h);
int _ggiSendKGICommand(ggi_visual_t vis,int cmd,void *arg);

/* visual.c */
void *_ggi_malloc(size_t siz);
void *_ggi_calloc(size_t siz);
void *_ggi_realloc(void *ptr, size_t siz);
void _ggi_mem_error(void);
void _ggiZapMode(ggi_visual *vis,ggi_uint types);

ggi_visual *_ggiNewVisual(void);
void _ggiDestroyVisual(ggi_visual *vis);

#define LIBGGI_EXT(vis,extid)	(vis->extlist[(extid)].private)

#define LIBGGI_FLAGS(vis)	(vis->flags)
#define LIBGGI_FD(vis)		(vis->fd)
#define LIBGGI_SELECT_FD(vis)	(vis->select_fd)
#define LIBGGI_EVMASK(vis)	(vis->evmask)

#define LIBGGI_MODE(vis)	(vis->mode)
#define LIBGGI_PIXFMT(vis)	(vis->pixfmt)
#define LIBGGI_GC(vis)		(vis->gc)
#define LIBGGI_GC_FGCOLOR(vis)	(vis->gc->fg_color)
#define LIBGGI_GC_BGCOLOR(vis)	(vis->gc->bg_color)

#define LIBGGI_APPLIST(vis)	(vis->app_dbs)
#define LIBGGI_PRIVLIST(vis)	(vis->priv_dbs)
#define LIBGGI_APPBUFS(vis)	(LIBGGI_APPLIST(vis)->bufs)
#define LIBGGI_PRIVBUFS(vis)	(LIBGGI_PRIVLIST(vis)->bufs)
#define LIBGGI_CURREAD(vis)	(vis->r_frame->read)
#define LIBGGI_CURWRITE(vis)	(vis->w_frame->write)

#define LIBGGI_EVQUEUE(vis)	(vis->evqueue)
#define LIBGGI_DLHANDLE(vis)	(vis->dlhandle)
#define LIBGGI_PRIVATE(vis)	(vis->targetpriv)

#define LIBGGI_X(vis)		(vis->mode->visible.x)
#define LIBGGI_Y(vis)		(vis->mode->visible.y)
#define LIBGGI_VIRTX(vis)	(vis->mode->virt.x)
#define LIBGGI_VIRTY(vis)	(vis->mode->virt.y)
#define LIBGGI_GT(vis)		(vis->mode->graphtype)

#define LIBGGI_FB_SIZE(mode)	(((GT_SIZE(mode->graphtype)*mode->virt.x*mode->virt.y)+7)/8)
#define LIBGGI_FB_R_STRIDE(vis)	(vis->r_frame->buffer.plb.stride)
#define LIBGGI_FB_W_STRIDE(vis)	(vis->w_frame->buffer.plb.stride)

#define LIBGGI_R_BPLAN(vis)	(vis->r_frame->buffer.bplan)
#define LIBGGI_W_BPLAN(vis)	(vis->w_frame->buffer.bplan)
#define LIBGGI_R_IPLAN(vis)	(vis->r_frame->buffer.iplan)
#define LIBGGI_W_IPLAN(vis)	(vis->w_frame->buffer.iplan)


#endif /* _ggi_internal_h_ */
