#include "config.h"

#if SIZEOF_CHAR == 1
typedef signed char		sint8;
typedef unsigned char		uint8;
#elif SIZEOF_SHORT == 1
typedef signed short		sint8;
typedef unsigned short		uint8;
#elif SIZEOF_INT == 1
typedef signed int		sint8;
typedef unsigned int		uint8;
#else
#error No 8-bit datatype on this system???
#endif

#if SIZEOF_CHAR == 2
typedef signed char		sint16;
typedef unsigned char		uint16;
#elif SIZEOF_SHORT == 2
typedef signed short		sint16;
typedef unsigned short		uint16;
#elif SIZEOF_INT == 2
typedef signed int		sint16;
typedef unsigned int		uint16;
#elif SIZEOF_LONG == 2
typedef signed long		sint16;
typedef unsigned long		uint16;
#else
#error No 16-bit datatype on this system???
#endif

#if SIZEOF_CHAR == 4
typedef signed char		sint16;
typedef unsigned char		uint16;
#elif SIZEOF_SHORT == 4
typedef signed short		sint32;
typedef unsigned short		uint32;
#elif SIZEOF_INT == 4
typedef signed int		sint32;
typedef unsigned int		uint32;
#elif SIZEOF_LONG == 4
typedef signed long		sint32;
typedef unsigned long		uint32;
#elif SIZEOF_LONG_LONG == 4
typedef signed long long	sint32;
typedef unsigned long long	uint32;
#else
#error No 32-bit datatype on this system???
#endif

#if SIZEOF_INT >= 4
typedef	signed int		ggi_sint;
typedef unsigned int		ggi_uint;
#elif SIZEOF_LONG >= 4
typedef	signed long		ggi_sint;
typedef unsigned long		ggi_uint;
#elif SIZEOF_LONG_LONG >= 4
typedef	signed long long	ggi_sint;
typedef unsigned long long	ggi_uint;
#else
/* If we get here something is really, _really_ broken */
#error 32-bit datatype only exists sometimes?!?
#endif
