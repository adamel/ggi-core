INCLUDES = -I${top_srcdir}/include ${extra_includes}
linear_1_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linear_1.la

linear_1_la_SOURCES = color.c copybox.c gtext.c hline.c pixel.c visual.c \
	vline.c

sublibdir = ${libdir}/ggi/default
