INCLUDES = -I${top_srcdir}/include
tile_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = tile.la

tile_la_SOURCES = color.c frames.c line.c mode.c stubs.c visual.c

sublibdir = ${libdir}/ggi/display
