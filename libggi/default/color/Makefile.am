INCLUDES = -I${top_srcdir}/include
color_la_LIBADD = ${top_builddir}/ggi/libggi.la -lm
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = color.la

color_la_SOURCES = color.c pack.c gamma.c visual.c

sublibdir = ${libdir}/ggi/default
