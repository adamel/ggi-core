#ifndef _GGI_INTERNAL_DEBUG_H
#define _GGI_INTERNAL_DEBUG_H

#include <stdio.h>
#include <stdarg.h>
#include <ggi/types.h>

extern uint32 _ggiDebugState;

/* debug.c */
void _ggi_dprint(uint32 type, const char *file, int line, const char *format, ...);

/* Debugging types
 * bit 0 is reserved! */

#define GGIDEBUG_CORE		(1<<1)	/*   2 */
#define GGIDEBUG_MODE		(1<<2)	/*   4 */
#define GGIDEBUG_COLOR		(1<<3)	/*   8 */
#define GGIDEBUG_DRAW		(1<<4)	/*  16 */
#define GGIDEBUG_MISC		(1<<5)	/*  32 */
#define GGIDEBUG_LIBS		(1<<6)	/*  64 */
#define GGIDEBUG_EVENTS		(1<<7)	/* 128 */

#define GGIDEBUG_ALL	0xffffffff

#ifndef __GNUC__
extern void DPRINT(const char *format,...);
#define DPRINT_CORE	DPRINT
#define DPRINT_MODE	DPRINT
#define DPRINT_COLOR	DPRINT
#define DPRINT_DRAW	DPRINT
#define DPRINT_MISC	DPRINT
#define DPRINT_LIBS	DPRINT
#define DPRINT_EVENTS	DPRINT

#else /* !__GNUC__ */

#ifdef DEBUG
#define DPRINT(form,args...)	    _ggi_dprint(GGIDEBUG_ALL,__FILE__,__LINE__,form, ##args)
#define DPRINT_CORE(form,args...)   _ggi_dprint(GGIDEBUG_CORE,__FILE__,__LINE__,form, ##args)
#define DPRINT_MODE(form,args...)   _ggi_dprint(GGIDEBUG_MODE,__FILE__,__LINE__,form, ##args)
#define DPRINT_COLOR(form,args...)  _ggi_dprint(GGIDEBUG_COLOR,__FILE__,__LINE__,form, ##args)
#define DPRINT_DRAW(form,args...)   _ggi_dprint(GGIDEBUG_DRAW,__FILE__,__LINE__,form, ##args)
#define DPRINT_MISC(form,args...)   _ggi_dprint(GGIDEBUG_MISC,__FILE__,__LINE__,form, ##args)
#define DPRINT_LIBS(form,args...)   _ggi_dprint(GGIDEBUG_LIBS,__FILE__,__LINE__,form, ##args)
#define DPRINT_EVENTS(form,args...) _ggi_dprint(GGIDEBUG_EVENTS,__FILE__,__LINE__,form, ##args)
#else /* DEBUG */
#define DPRINT(form,args...)		do { } while (0)
#define DPRINT_CORE(form,args...)	do { } while (0)
#define DPRINT_MODE(form,args...)	do { } while (0)
#define DPRINT_COLOR(form,args...)	do { } while (0)
#define DPRINT_DRAW(form,args...)	do { } while (0)
#define DPRINT_MISC(form,args...)	do { } while (0)
#define DPRINT_LIBS(form,args...)	do { } while (0)
#define DPRINT_EVENTS(form,args...)	do { } while (0)
#endif /* DEBUG */
#endif /* !__GNUC__ */

#define DPRINT_ALL			DPRINT

#ifdef DEBUG
#define LIBGGI_ASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LIBGGI:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#define LIBGGI_APPASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LIBGGI:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#else 
#define LIBGGI_ASSERT(x,str)	do { } while (0)
#define LIBGGI_APPASSERT(x,str)	do { } while (0)
#endif /* DEBUG */

#endif /* _GGI_INTERNAL_DEBUG_H */
