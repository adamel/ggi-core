#ifndef _debug_h_
#define _debug_h_

#include <stdio.h>
#include <stdarg.h>

extern int _ggiDebugState;

#ifdef __GNUC__

void _ggi_dprint(const char *file,int line,const char *format,...);

#ifdef DEBUG
#define DPRINT(form,args...)  _ggi_dprint(__FILE__,__LINE__,form, ##args)
#define LIBGGI_ASSERT(x,str) \
{ if (x) { \
		fprintf(stderr,"LIBGGI:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
		exit(1); \
} }
#define LIBGGI_APPASSERT(x,str) \
{ if (x) { \
		fprintf(stderr,"LIBGGI:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
		exit(1); \
} }
#else /* DEBUG */
#define DPRINT(form,args...) {}
#define LIBGGI_ASSERT(x,str) {}
#define LIBGGI_APPASSERT(x,str) {}
#endif /* DEBUG */

#else /* __GNUC__ */

extern void DPRINT(const char *format,...);

#ifdef DEBUG
#define LIBGGI_ASSERT(x,str) \
{ if (x) { \
		fprintf(stderr,"LIBGGI: INTERNAL ERROR: %s\n",str); \
		exit(1); \
} }
#define LIBGGI_APPASSERT(x,str) \
{ if (x) { \
		fprintf(stderr,"LIBGGI: APPLICATION ERROR: %s\n",str); \
		exit(1); \
} }
#else /* DEBUG */
#define LIBGGI_ASSERT(x,str) {}
#define LIBGGI_APPASSERT(x,str) {}
#endif /* DEBUG */

#endif /* __GNUC__ */

#endif /* _debug_h_ */
