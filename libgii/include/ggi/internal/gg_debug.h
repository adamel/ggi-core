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
GGAPIVAR uint32 _ggDebugState;
GGAPIVAR int    _ggDebugSync;

__END_DECLS

/* Debugging types
 * bit 0 is reserved! */

#define GGDEBUG_CORE		(1<<1)	/*   2 */
#define GGDEBUG_MISC		(1<<5)	/*  32 */
#define GGDEBUG_DL		(1<<6)	/*  64 */
#define GGDEBUG_LOCK		(1<<7)	/* 128 */
#define GGDEBUG_TASK		(1<<8)	/* 256 */

#define GGDEBUG_ALL	0xffffffff

#ifdef __GNUC__

#ifdef DEBUG
#define GGDPRINT(args...)        if (_ggDebugState) { ggDPrintf(_ggDebugSync,"LibGG",args); }
#define GGDPRINT_CORE(args...)   if (_ggDebugState & GGDEBUG_CORE) { ggDPrintf(_ggDebugSync,"LibGG",args); }
#define GGDPRINT_MISC(args...)   if (_ggDebugState & GGDEBUG_MISC) { ggDPrintf(_ggDebugSync,"LibGG",args); }
#define GGDPRINT_DL(args...)   if (_ggDebugState & GGDEBUG_DL) { ggDPrintf(_ggDebugSync,"LibGG",args); }
#define GGDPRINT_LOCK(args...) if (_ggDebugState & GGDEBUG_LOCK) { ggDPrintf(_ggDebugSync,"LibGG",args); }
#define GGDPRINT_TASK(args...) if (_ggDebugState & GGDEBUG_TASK) { ggDPrintf(_ggDebugSync,"LibGG",args); }

#else /* DEBUG */
#define GGDPRINT(form,args...)		do{}while(0)
#define GGDPRINT_CORE(form,args...)	do{}while(0)
#define GGDPRINT_MISC(form,args...)	do{}while(0)
#define GGDPRINT_DL(args...)            do{}while(0)
#define GGDPRINT_LOCK(args...)          do{}while(0)
#define GGDPRINT_TASK(args...)          do{}while(0)
#endif /* DEBUG */

#else /* __GNUC__ */

__BEGIN_DECLS

static inline void GGDPRINT(const char *form,...)
{
#ifdef DEBUG
	if (_ggDebugState) {
		va_list args;

		fprintf(stderr, "LibGG: ");
		va_start(args, form);
		vfprintf(stderr, form, args);
		va_end(args);
		if (_ggDebugSync) fflush(stderr);
	}
#endif
}

static inline void GGDPRINT_CORE(const char *form,...)
{
#ifdef DEBUG
	if (_ggDebugState & GGDEBUG_CORE) {
		va_list args;

		fprintf(stderr, "LibGG: ");
		va_start(args, form);
		vfprintf(stderr, form, args);
		va_end(args);
		if (_ggDebugSync) fflush(stderr);
	}
#endif
}

static inline void GGDPRINT_MISC(const char *form,...)
{
#ifdef DEBUG
	if (_ggDebugState & GGDEBUG_MISC) {
		va_list args;

		fprintf(stderr, "LibGG: ");
		va_start(args, form);
		vfprintf(stderr, form, args);
		va_end(args);
		if (_ggDebugSync) fflush(stderr);
	}
#endif
}

static inline void GGDPRINT_LIBS(const char *form,...)
{
#ifdef DEBUG
	if (_ggDebugState & GGDEBUG_LIBS) {
		va_list args;

		fprintf(stderr, "LibGG: ");
		va_start(args, form);
		vfprintf(stderr, form, args);
		va_end(args);
		if (_ggDebugSync) fflush(stderr);
	}
#endif
}

static inline void GGDPRINT_EVENTS(const char *form,...)
{
#ifdef DEBUG
	if (_ggDebugState & GGDEBUG_EVENTS) {
		va_list args;

		fprintf(stderr, "LibGG: ");
		va_start(args, form);
		vfprintf(stderr, form, args);
		va_end(args);
		if (_ggDebugSync) fflush(stderr);
	}
#endif
}

__END_DECLS

#endif /* __GNUC__ */


#ifdef DEBUG
#define LIBGG_ASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LIBGG:%s:%d: INTERNAL ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#define LIBGG_APPASSERT(x,str) \
{ if (!(x)) { \
	fprintf(stderr,"LIBGG:%s:%d: APPLICATION ERROR: %s\n",__FILE__,__LINE__,str); \
	exit(1); \
} }
#else 
#define LIBGG_ASSERT(x,str)	do{}while(0)
#define LIBGG_APPASSERT(x,str)	do{}while(0)
#endif /* DEBUG */

#ifdef DEBUG
# define GGD0(x)	x
#else
# define GGD0(x)	/* empty */
#endif

#ifdef GGDLEV
# if GGDLEV == 1
#  define GGD1(x)	x
#  define GGD2(x)	/* empty */
#  define GGD3(x)	/* empty */
# elif GGDLEV == 2
#  define GGD1(x)	x
#  define GGD2(x)	x
#  define GGD3(x)	/* empty */
# elif GGDLEV > 2
#  define GGD1(x)	x
#  define GGD2(x)	x
#  define GGD3(x)	x
# endif
#else
# define GGD1(x)	/* empty */
# define GGD2(x)	/* empty */
# define GGD3(x)	/* empty */
#endif

#endif /* _GGI_INTERNAL_GG_DEBUG_H */
