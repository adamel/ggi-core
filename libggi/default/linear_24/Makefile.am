INCLUDES = -I${top_srcdir}/include
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = linear_24.la

linear_24_la_SOURCES = copybox.c hline.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/default
