/* $Id$
******************************************************************************

   LibGII debugging macros

   Copyright (C) 1998-1999 Marcus Sundberg	[marcus@ggi-project.org]
  
   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#ifndef _GGI_INTERNAL_GII_DEBUG_H
#define _GGI_INTERNAL_GII_DEBUG_H

#include <stdio.h>
#include <stdarg.h>
#include <ggi/system.h>
#include <ggi/gg.h>
#include <ggi/gii-defs.h>


__BEGIN_DECLS

/* Exported variables */
GIIAPIVAR uint32 _giiDebug;

__END_DECLS

/* Debugging types
 * bit 0 is reserved! */

#define GIIDEBUG_CORE		(1<<1)	/*   2 */
#define GIIDEBUG_MISC		(1<<5)	/*  32 */
#define GIIDEBUG_LIBS		(1<<6)	/*  64 */
#define GIIDEBUG_EVENTS		(1<<7)	/* 128 */

#define GIIDEBUG_ALL	 0x7fffffff
#define GIIDEBUG_SYNC	 0x80000000

#define GIIDEBUG_ISSYNC  (_giiDebug&GIIDEBUG_SYNC)

#ifdef __GNUC__

#ifdef DEBUG
#define GIIDPRINT(args,...)        if (_giiDebug&GIIDEBUG_ALL)    ggDPrintf(GIIDEBUG_ISSYNC,"LibGII",args)
#define GIIDPRINT_CORE(args,...)   if (_giiDebug&GIIDEBUG_CORE)   ggDPrintf(GIIDEBUG_ISSYNC,"LibGII",args)
#define GIIDPRINT_MISC(args,...)   if (_giiDebug&GIIDEBUG_MISC)   ggDPrintf(GIIDEBUG_ISSYNC,"LibGII",args)
#define GIIDPRINT_LIBS(args,...)   if (_giiDebug&GIIDEBUG_LIBS)   ggDPrintf(GIIDEBUG_ISSYNC,"LibGII",args)
#define GIIDPRINT_EVENTS(args,...) if (_giiDebug&GIIDEBUG_EVENTS) ggDPrintf(GIIDEBUG_ISSYNC,"LibGII",args)
#else /* DEBUG */
#define GIIDPRINT(args,...)        do{}while(0)
#define GIIDPRINT_CORE(args,...)   do{}while(0)
#define GIIDPRINT_MISC(args,...)   do{}while(0)
#define GIIDPRINT_LIBS(args,...)   do{}while(0)
#define GIIDPRINT_EVENTS(args,...) do{}while(0)
#endif /* DEBUG */

#else /* __GNUC__ */

__BEGIN_DECLS

#ifdef DEBUG
#define GIIDPRINTIF(mask) do {                   \
    if (_giiDebug & mask) {                      \
	    va_list args;                        \
	    fprintf(stderr, "LibGII: ");         \
	    va_start(args, form);                \
	    vfprintf(stderr, form, args);        \
	    va_end(args);                        \
	    if (GIIDEBUG_ISSYNC) fflush(stderr); \
    }                                            \
} while(0)
#else /* DEBUG */
#define GIIDPRINTIF(mask)  do{}while(0)
#endif  /* DEBUG */

static inline void GIIDPRINT(const char *form,...)        { GIIDPRINTIF(GIIDEBUG_ALL);    }
static inline void GIIDPRINT_CORE(const char *form,...)   { GIIDPRINTIF(GIIDEBUG_CORE);   }
static inline void GIIDPRINT_MISC(const char *form,...)   { GIIDPRINTIF(GIIDEBUG_MISC);   }
static inline void GIIDPRINT_LIBS(const char *form,...)   { GIIDPRINTIF(GIIDEBUG_LOCK);   }
static inline void GIIDPRINT_EVENTS(const char *form,...) { GIIDPRINTIF(GIIDEBUG_EVENTS); }


__END_DECLS

#endif /* __GNUC__ */


#ifdef DEBUG
#define LIBGII_ASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LIBGII:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#define LIBGII_APPASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LIBGII:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#else 
#define LIBGII_ASSERT(x,str)	do{}while(0)
#define LIBGII_APPASSERT(x,str)	do{}while(0)
#endif /* DEBUG */

#ifdef DEBUG
# define GIID0(x)	x
#else
# define GIID0(x)	/* empty */
#endif

#ifdef GIIDLEV
# if GIIDLEV == 1
#  define GIID1(x)	x
#  define GIID2(x)	/* empty */
#  define GIID3(x)	/* empty */
# elif GIIDLEV == 2
#  define GIID1(x)	x
#  define GIID2(x)	x
#  define GIID3(x)	/* empty */
# elif GIIDLEV > 2
#  define GIID1(x)	x
#  define GIID2(x)	x
#  define GIID3(x)	x
# endif
#else
# define GIID1(x)	/* empty */
# define GIID2(x)	/* empty */
# define GIID3(x)	/* empty */
#endif

#endif /* _GGI_INTERNAL_GII_DEBUG_H */
