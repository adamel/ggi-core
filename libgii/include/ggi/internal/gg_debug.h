/* $Id$
******************************************************************************

   LibGG debugging macros

   Copyright (C) 2004      Eric Faurot          [eric.faurot@info.unicaen.fr]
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

#ifndef _GGI_INTERNAL_GG_DEBUG_H
#define _GGI_INTERNAL_GG_DEBUG_H

#include <stdio.h>
#include <stdarg.h>
#include <ggi/system.h>
#include <ggi/gg.h>
#include <ggi/gg-defs.h>


__BEGIN_DECLS

/* Exported variables */
GGAPIVAR uint32 _ggDebug;

__END_DECLS

/* Debugging types
 * bit 0 is reserved! */

#define GGDEBUG_CORE		(1<<1)	/*   2 */
#define GGDEBUG_MISC		(1<<5)	/*  32 */
#define GGDEBUG_LOCK		(1<<6)	/*  64 */
#define GGDEBUG_TASK		(1<<7)	/* 128 */
#define GGDEBUG_BNDL		(1<<8)	/* 256 */

#define GGDEBUG_ALL	 0x7fffffff
#define GGDEBUG_SYNC	 0x80000000

#define GGDEBUG_ISSYNC  (_ggDebug&GGDEBUG_SYNC)

#ifdef __GNUC__

#ifdef DEBUG
#define GGDPRINT(args...)      if (_ggDebug&GGDEBUG_ALL)  ggDPrintf(GGDEBUG_ISSYNC,"LibGG",args)
#define GGDPRINT_CORE(args...) if (_ggDebug&GGDEBUG_CORE) ggDPrintf(GGDEBUG_ISSYNC,"LibGG",args)
#define GGDPRINT_MISC(args...) if (_ggDebug&GGDEBUG_MISC) ggDPrintf(GGDEBUG_ISSYNC,"LibGG",args)
#define GGDPRINT_LOCK(args...) if (_ggDebug&GGDEBUG_LOCK) ggDPrintf(GGDEBUG_ISSYNC,"LibGG",args)
#define GGDPRINT_TASK(args...) if (_ggDebug&GGDEBUG_TASK) ggDPrintf(GGDEBUG_ISSYNC,"LibGG",args)
#define GGDPRINT_BNDL(args...) if (_ggDebug&GGDEBUG_BNDL) ggDPrintf(GGDEBUG_ISSYNC,"LibGG",args)

#else /* DEBUG */
#define GGDPRINT(form, args...)       do{}while(0)
#define GGDPRINT_CORE(form, args...)  do{}while(0)
#define GGDPRINT_MISC(form, args...)  do{}while(0)
#define GGDPRINT_LOCK(form, args...)  do{}while(0)
#define GGDPRINT_TASK(form, args...)  do{}while(0)
#define GGDPRINT_BNDL(form, args...)  do{}while(0)
#endif /* DEBUG */

#else /* __GNUC__ */

__BEGIN_DECLS

#ifdef DEBUG
#define GGDPRINTIF(mask) do {                   \
    if (_ggDebug & mask) {                      \
	    va_list args;                       \
	    fprintf(stderr, "LibGG: ");         \
	    va_start(args, form);               \
	    vfprintf(stderr, form, args);       \
	    va_end(args);                       \
	    if (GGDEBUG_ISSYNC) fflush(stderr); \
    }                                           \
} while(0)
#else
#define GGDPRINTIF(mask)  do{}while(0)
#endif

static inline void GGDPRINT(const char *form,...)      { GGDPRINTIF(GGDEBUG_ALL);  }
static inline void GGDPRINT_CORE(const char *form,...) { GGDPRINTIF(GGDEBUG_CORE); }
static inline void GGDPRINT_MISC(const char *form,...) { GGDPRINTIF(GGDEBUG_MISC); }
static inline void GGDPRINT_LOCK(const char *form,...) { GGDPRINTIF(GGDEBUG_LOCK); }
static inline void GGDPRINT_TASK(const char *form,...) { GGDPRINTIF(GGDEBUG_TASK); }
static inline void GGDPRINT_BNDL(const char *form,...) { GGDPRINTIF(GGDEBUG_BNDL); }

#undef GGDPRINTIF

__END_DECLS

#endif /* __GNUC__ */

#endif /* _GGI_INTERNAL_GG_DEBUG_H */
