#include "config.h"

#ifdef HAVE_SYS_TIME_H
#define inc1 #include <sys/time.h>
#else
#define inc1 #include <time.h>
#endif

inc1
