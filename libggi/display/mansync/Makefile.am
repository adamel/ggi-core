INCLUDES = -I${top_srcdir}/include -I${top_srcdir}/../libgii/include
mansync_la_LIBADD = ${top_builddir}/ggi/libggi.la ${THREADLIBS}
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = mansync.la

mansync_la_SOURCES = mansync.c visual.c

sublibdir = ${libdir}/ggi/display
