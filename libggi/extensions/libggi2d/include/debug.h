#ifndef _debug_h_
#define _debug_h_

#include <stdio.h>
#include <stdarg.h>

extern int ggi2dDebugState;

void _DPRINT(const char *file,int line,const char *format,...);

#define DPRINT(form,args...)  _DPRINT(__FILE__,__LINE__,form, ##args)

#endif /* _debug_h_ */
