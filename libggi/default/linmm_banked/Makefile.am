INCLUDES = -I${top_srcdir}/include ${extra_includes}
linmm_banked_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linmm_banked.la

linmm_banked_la_SOURCES = hline.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/default
