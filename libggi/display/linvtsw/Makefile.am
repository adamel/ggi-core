INCLUDES = -I${top_srcdir}/include ${extra_includes}
lin_vtsw_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = lin_vtsw.la

lin_vtsw_la_SOURCES = visual.c

sublibdir = ${libdir}/ggi/display
