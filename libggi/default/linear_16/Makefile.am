INCLUDES = -I${top_srcdir}/include
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linear_16.la

linear_16_la_SOURCES = copybox.c hline.c line.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/default
