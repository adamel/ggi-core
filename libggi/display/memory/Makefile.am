INCLUDES = -I${top_srcdir}/include
memory_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = memory.la

memory_la_SOURCES = mode.c visual.c

sublibdir = ${libdir}/ggi/display
