/* Define if symbols are prefixed with underscore */
#undef SYMBOL_UNDERSCORE

/* Tag to identify path to libgii.conf */
#define GIIPATHTAG	FIXME_DEFINE_THIS!

/* Name of LibGII master config file */
#define GIICONFFILE	FIXME_DEFINE_THIS!

/* Tag plus path to config dir */
#define GIICONFDIR	FIXME_DEFINE_THIS!

/* The length of the tag */
#define GIITAGLEN	FIXME_DEFINE_THIS!

/* Define if your system has dlopen */
#undef HAVE_DLOPEN

/* Define if ggUSleep is a #define in ggi/system.h */
#undef GG_USLEEP_DEFINED

/* Define if ggCurTime is a #define in ggi/system.h */
#undef GG_CURTIME_DEFINED

/* Define if sys/ioctl.h defines TIOCMSET */
#undef HAVE_TIOCMSET

/* Define if your libc has a __malloc_hook */
#undef HAVE_MALLOC_HOOK

/*  Define if you have the nanosleep function.  */
#undef HAVE_NANOSLEEP

/*  Define if you have the sched_yield function.  */
#undef HAVE_SCHED_YIELD

/*  Defines for optional host-dependent ifdefs */
#undef COMPILING_FOR_X86
#undef COMPILING_FOR_SPARC64
#undef COMPILING_FOR_ALPHA

/*  Defines if CC can compile various asm opcodes  */
#undef CC_CAN_CPUID
#undef CC_CAN_AMASK
