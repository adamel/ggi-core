INCLUDES = -I${top_srcdir}/include
monotext_la_LIBADD = ${top_builddir}/ggi/libggi.la -lm
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = monotext.la

monotext_la_SOURCES = color.c draw.c mode.c monotext.c visual.c

sublibdir = ${libdir}/ggi/display
