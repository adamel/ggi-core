INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = text_16.la

text_16_la_SOURCES = color.c gtext.c pixel.c visual.c

sublibdir = ${libdir}/ggi/default
