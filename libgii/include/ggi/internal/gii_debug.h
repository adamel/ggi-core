/* $Id$
***************************************************************************

   LibGII debugging macros

   Copyright (C) 1998	Marcus Sundberg		[marcus@ggi-project.org]
  
   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License as published by the Free Software Foundation; either
   version 2 of the License, or (at your option) any later version.
 
   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.
 
   You should have received a copy of the GNU Library General Public
   License along with this library; if not, write to the Free
   Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.

***************************************************************************
*/

#ifndef _GII_INTERNAL_DEBUG_H
#define _GII_INTERNAL_DEBUG_H

#include <stdio.h>
#include <stdarg.h>
#include <ggi/types.h>

extern uint32 _giiDebugState;
extern int _giiDebugSync;

/* debug.c */
void _gii_dprint(uint32 type, const char *file, int line, const char *format, ...);

/* Debugging types
 * bit 0 is reserved! */

#define GIIDEBUG_CORE		(1<<1)	/*   2 */
#define GIIDEBUG_MODE		(1<<2)	/*   4 */
#define GIIDEBUG_COLOR		(1<<3)	/*   8 */
#define GIIDEBUG_DRAW		(1<<4)	/*  16 */
#define GIIDEBUG_MISC		(1<<5)	/*  32 */
#define GIIDEBUG_LIBS		(1<<6)	/*  64 */
#define GIIDEBUG_EVENTS		(1<<7)	/* 128 */

#define GIIDEBUG_ALL	0xffffffff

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
#define DPRINT(form,args...)	    _gii_dprint(GIIDEBUG_ALL,__FILE__,__LINE__,form, ##args)
#define DPRINT_CORE(form,args...)   _gii_dprint(GIIDEBUG_CORE,__FILE__,__LINE__,form, ##args)
#define DPRINT_MODE(form,args...)   _gii_dprint(GIIDEBUG_MODE,__FILE__,__LINE__,form, ##args)
#define DPRINT_COLOR(form,args...)  _gii_dprint(GIIDEBUG_COLOR,__FILE__,__LINE__,form, ##args)
#define DPRINT_DRAW(form,args...)   _gii_dprint(GIIDEBUG_DRAW,__FILE__,__LINE__,form, ##args)
#define DPRINT_MISC(form,args...)   _gii_dprint(GIIDEBUG_MISC,__FILE__,__LINE__,form, ##args)
#define DPRINT_LIBS(form,args...)   _gii_dprint(GIIDEBUG_LIBS,__FILE__,__LINE__,form, ##args)
#define DPRINT_EVENTS(form,args...) _gii_dprint(GIIDEBUG_EVENTS,__FILE__,__LINE__,form, ##args)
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
#define LIBGII_ASSERT(x,str)	do { } while (0)
#define LIBGII_APPASSERT(x,str)	do { } while (0)
#endif /* DEBUG */

#endif /* _GII_INTERNAL_DEBUG_H */
