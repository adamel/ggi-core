#include "config.h"

#ifdef WORDS_BIGENDIAN
#define mydef1 #define GGI_BIG_ENDIAN		1
#undef GGI_LITTLE_ENDIAN
#else
#define mydef1 #define GGI_LITTLE_ENDIAN		1
#undef GGI_BIG_ENDIAN
#endif


mydef1
