INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linear_4.la

linear_4_la_SOURCES = color.c copybox.c hline.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/default
