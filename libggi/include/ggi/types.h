/* $Id$
***************************************************************************

   LibGGI general definitions, data structures, etc.

   Copyright (C) 1995-1996	Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 1995-1996	Steffen Seeger	[seeger@ggi-project.org]
  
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

#ifndef	_GGI_TYPES_H
#define	_GGI_TYPES_H

/*	NOTE: The following definitions allow for compiling libggi on
 *	      many platforms, and will hopefully help porting KGI in
 *            the future.
 *
 *            POSIX 1003.1g then GCC 2.7 extensions for specifying a particular
 *	      integer size are used if available, then we revert to
 *	      arch-checking if not. Hopefully all new platforms will use gcc
 *	      as a compiler anyway. --Emmanuel
 */

#include <ggi/config.h>

#if defined (__GNUC__) && (__GNUC__ >= 2) && (__GNUC_MINOR__ >= 7)
#define __GGI_GNUC_TYPES__
#endif

#if \
!defined(__BIT_TYPES_DEFINED__) && \
!defined(__GGI_GNUC_TYPES__) && \
!defined(__alpha__) && !defined(__alpha) && \
!defined(__mips) && \
!defined(__hp9000s800) && \
!(defined(__i386__) && (defined(__linux__) || \
			defined(__CYGWIN32__))) && \
!defined(__MINGW32__)
	#error non-supported platform, please check this code!
#endif

/* -----------------------------------------------------------------------------
**	Basic data types
** -----------------------------------------------------------------------------
**
**	integer types
**		naming convention: (unsigned ? 'u' : 's') ## <base type>
**		where <base type> is one of the following
**
**		int		fastest, depends on architecture >= 32 bit
**		intl		highest precision int, depends on architecture
**		int{8,16,32,64}	{8,16,32,64} bit integer
**
*/

#include <errno.h>
#include <sys/types.h>

#if     defined(__BIT_TYPES_DEFINED__)

typedef int8_t			sint8;
typedef u_int8_t		uint8;

typedef int16_t			sint16;
typedef u_int16_t		uint16;

typedef int32_t			sint32;
typedef u_int32_t		uint32;

typedef int64_t			sint64;
typedef u_int64_t		uint64;

/* highest precision integer */
typedef sint64			ggi_sintl;
typedef uint64			ggi_uintl;

#elif   defined(__GGI_GNUC_TYPES__)

typedef signed int		sint8	__attribute__ ((__mode__ (QI)));
typedef unsigned int		uint8	__attribute__ ((__mode__ (QI)));

typedef signed int		sint16	__attribute__ ((__mode__ (HI)));
typedef unsigned int		uint16	__attribute__ ((__mode__ (HI)));

typedef signed int		sint32	__attribute__ ((__mode__ (SI)));
typedef unsigned int		uint32	__attribute__ ((__mode__ (SI)));

typedef signed int		sint64	__attribute__ ((__mode__ (DI)));
typedef unsigned int		uint64	__attribute__ ((__mode__ (DI)));

/* highest precision integer */
typedef sint64			ggi_sintl;
typedef uint64			ggi_uintl;

#elif defined(__alpha__) || defined(__alpha) || (_MIPS_SZLONG == 64)

typedef signed char		sint8;
typedef unsigned char		uint8;

typedef	signed short		sint16;
typedef	unsigned short		uint16;

typedef signed int		sint32;
typedef unsigned int		uint32;

typedef signed long		sint64;
typedef unsigned long		uint64;

/* highest precision integer	*/
typedef signed long		ggi_sintl;
typedef unsigned long		ggi_uintl;

#elif defined(__hp9000s800) || defined(__mips) || \
      (defined(__i386__) && (defined(__linux__) || \
			     defined(__CYGWIN32__))) || \
      defined(__MINGW32__)

typedef signed char		sint8;
typedef unsigned char		uint8;

typedef	signed short		sint16;
typedef	unsigned short		uint16;

typedef signed int		sint32;
typedef unsigned int		uint32;

#ifdef USE_LONGLONG
typedef signed long long	sint64;
typedef unsigned long long	uint64;

/* highest precision integer	*/
typedef signed long long	ggi_sintl;
typedef unsigned long long	ggi_uintl;

#else

typedef signed long		ggi_sintl;
typedef unsigned long		ggi_uintl;

#endif

#else
	#error	please define data types for this architecture.
#endif

/* fastest integer */
typedef	signed int		ggi_sint;
typedef unsigned int		ggi_uint;

#define	BITS_PER(x)	(sizeof(x)*8)

/* Endianess */
#if defined(__i386) || defined(__i386__) || defined(__alpha) || defined(__alpha__)
#define GGI_LITTLE_ENDIAN	1
#elif defined(__sparc__) || defined(__sparcc_v9__) || defined(__mc68000) || defined(__mc68000__) || defined(__mc68020) || defined(__mc68020__)
#define GGI_BIG_ENDIAN		1
#else
#error Unknown endianess, please check ggi/types.h!
#endif

/*\
|*|	includes
\*/

#include <ggi/events.h>

/*\
|*|	generic data types
\*/

#define        GGI_AUTO     (0)

typedef struct { sint16   x, y; }				ggi_coord;
typedef	uint32							ggi_pixel;

typedef	uint32							ggi_attr;
#define	ATTR_FGCOLOR	0x0000FF00	/* fgcolor clut index	*/
#define	ATTR_BGCOLOR	0x000000FF	/* bgcolor clut index	*/
#define	ATTR_NORMAL	0x00000000	/* normal style		*/
#define	ATTR_HALF	0x00010000	/* half intensity	*/
#define	ATTR_BRIGHT	0x00020000	/* high intensity	*/
#define	ATTR_INTENSITY	0x00030000	/* mask to get intensity*/
#define	ATTR_UNDERLINE	0x00040000	/* underline attribute	*/
#define	ATTR_BOLD	0x00080000	/* bold style		*/
#define	ATTR_ITALIC	0x00100000	/* italic style		*/
#define	ATTR_REVERSE	0x00200000	/* reverse fg/bg	*/
#define	ATTR_BLINK	0x00800000	/* enable blinking	*/
#define	ATTR_FONT	0xFF000000	/* font table		*/
#define	ATTR_COLOR(fg, bg)	((bg & 0xFF) | ((fg & 0xFF) << 8))

typedef struct { uint16 r,g,b,a; }				ggi_color;
typedef struct { uint16	size; ggi_color	*data; }		ggi_clut;
#define	GGI_COLOR_PRECISION 16	/* 16 bit per R,G, B value	*/

/*\
|*|	Graphtypes
\*/

typedef uint32 ggi_graphtype;

#define GT_DEPTH_SHIFT		(0)
#define GT_SIZE_SHIFT		(8)
#define GT_SUBSCHEME_SHIFT	(16)
#define GT_SCHEME_SHIFT		(24)

#define GT_DEPTH_MASK		(0xff << GT_DEPTH_SHIFT)
#define GT_SIZE_MASK		(0xff << GT_SIZE_SHIFT)
#define GT_SUBSCHEME_MASK	(0xff << GT_SUBSCHEME_SHIFT)
#define GT_SCHEME_MASK		(0xff << GT_SCHEME_SHIFT)

/* Macros to extract info from a ggi_graphtype. */
#define GT_DEPTH(x)		(((x) & GT_DEPTH_MASK) >> GT_DEPTH_SHIFT)
#define GT_SIZE(x)		(((x) & GT_SIZE_MASK) >> GT_SIZE_SHIFT)
#define GT_SUBSCHEME(x)		((x) & GT_SUBSCHEME_MASK)
#define GT_SCHEME(x)		((x) & GT_SCHEME_MASK)

/* Macros to set info in a ggi_graphtype. */
#define GT_SETDEPTH(gt,x) \
    do { (gt) = ((gt) & ~GT_DEPTH_MASK) | ((x)<<GT_DEPTH_SHIFT); } while (0)
#define GT_SETSIZE(gt,x) \
    do { (gt) = ((gt) & ~GT_SIZE_MASK) | ((x)<<GT_SIZE_SHIFT); } while (0)
#define GT_SETSUBSCHEME(gt,x) \
    do { (gt) = ((gt) & ~GT_SUBSCHEME_MASK) | (x); } while (0)
#define GT_SETSCHEME(gt,x) \
    do { (gt) = ((gt) & ~GT_SCHEME_MASK) | (x); } while (0)

/* Enumerated schemes */
#define GT_TEXT			((0x01) << GT_SCHEME_SHIFT)
#define GT_TRUECOLOR		((0x02) << GT_SCHEME_SHIFT)
#define GT_GREYSCALE		((0x03) << GT_SCHEME_SHIFT)
#define GT_PALETTE		((0x04) << GT_SCHEME_SHIFT)

/* Subschemes */
#define GT_SUB_REVERSE_ENDIAN   ((0x01) << GT_SUBSCHEME_SHIFT)
#define GT_SUB_HIGHBIT_RIGHT    ((0x02) << GT_SUBSCHEME_SHIFT)
#define GT_SUB_PACKED_GETPUT    ((0x04) << GT_SUBSCHEME_SHIFT)

/* Macro that constructs a graphtype */
#define GT_CONSTRUCT(depth,scheme,size) \
	((depth) | (scheme) | ((size) << GT_SIZE_SHIFT))


/* Common graphtypes */
#define GT_TEXT16	GT_CONSTRUCT(4, GT_TEXT, 16)
#define GT_TEXT32	GT_CONSTRUCT(8, GT_TEXT, 32)
#define GT_1BIT		GT_CONSTRUCT(1, GT_PALETTE, 1)
#define GT_2BIT		GT_CONSTRUCT(2, GT_PALETTE, 2)
#define GT_4BIT		GT_CONSTRUCT(4, GT_PALETTE, 4)
#define GT_8BIT		GT_CONSTRUCT(8, GT_PALETTE, 8)
#define GT_15BIT	GT_CONSTRUCT(15, GT_TRUECOLOR, 16)
#define GT_16BIT	GT_CONSTRUCT(16, GT_TRUECOLOR, 16)
#define GT_24BIT	GT_CONSTRUCT(24, GT_TRUECOLOR, 24)
#define GT_32BIT	GT_CONSTRUCT(24, GT_TRUECOLOR, 32)
#define GT_AUTO		(0)
#define GT_INVALID	(0xffffffff)

/*\
|*|	ggi_mode structure
\*/

typedef struct		/* requested by user and changed by driver    */
{
	sint32		frames;		/* frames needed		    */
	ggi_coord	visible;	/* vis. pixels, may change slightly */
	ggi_coord	virt;		/* virtual pixels, may change	    */
	ggi_coord	size;		/* size of visible in mm	    */
	ggi_graphtype	graphtype;	/* which mode ?			    */
	ggi_coord	dpp;		/* dots per pixel		    */
} ggi_mode;

/*\
|*|	drawables and displays
\*/

typedef struct ggi_gc
{
	ggi_uint	version;

	ggi_pixel	fg_color;	/* foreground pixel value	*/
	ggi_pixel	bg_color;	/* background pixel value	*/

	ggi_coord	cliptl, clipbr;	/* clipping rectangle		*/
	ggi_pixel	plane_mask;	/* plane mask bits		*/

} ggi_gc;

typedef struct ggi_suggest {
	int	id;
	char	name[256];
	char	args[256];
} ggi_suggest;


#endif	/* #ifdef _GGI_TYPES_H */
