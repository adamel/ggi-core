INCLUDES = -I${top_srcdir}/include
multi_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = multi.la

multi_la_SOURCES = mode.c stubs.c visual.c

sublibdir = ${libdir}/ggi/display
