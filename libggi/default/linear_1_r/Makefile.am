INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linear_1_r.la

linear_1_r_la_SOURCES = gtext.c pixel.c visual.c

sublibdir = ${libdir}/ggi/default
