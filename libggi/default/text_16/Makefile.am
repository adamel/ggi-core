INCLUDES = -I${top_srcdir}/include
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = text_16.la

text_16_la_SOURCES = color.c gtext.c pixel.c visual.c

sublibdir = ${libdir}/ggi/default
