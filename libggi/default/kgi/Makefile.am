INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = genkgi.la

genkgi_la_SOURCES = box.c copybox.c line.c visual.c

sublibdir = ${libdir}/ggi/default
