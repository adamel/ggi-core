INCLUDES = -I${top_srcdir}/include
file_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = file.la

file_la_SOURCES = fileio.c mode.c ppm.c visual.c

sublibdir = ${libdir}/ggi/display
