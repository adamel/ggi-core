INCLUDES = -I${top_srcdir}/include ${extra_includes}
planar_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = planar.la

planar_la_SOURCES = pixel.c visual.c

sublibdir = ${libdir}/ggi/default
