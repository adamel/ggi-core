INCLUDES = -I${top_srcdir}/include
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = genkgi.la

genkgi_la_SOURCES = box.c copybox.c line.c visual.c

sublibdir = ${libdir}/ggi/default
