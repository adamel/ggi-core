INCLUDES = -I${top_srcdir}/include ${extra_includes}
m2164w_la_LIBADD = ${top_builddir}/ggi/libggi.la
m2164w_la_LDFLAGS = ${extra_libraries} -module -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = m2164w.la

m2164w_la_SOURCES = visual.c

sublibdir = ${libdir}/ggi/default/fbdev/mga
