INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linmm_banked.la

linmm_banked_la_SOURCES = hline.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/default
