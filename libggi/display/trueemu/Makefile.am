INCLUDES = -I${top_srcdir}/include
trueemu_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = trueemu.la

trueemu_la_SOURCES = blit24.c blit32.c frames.c mode.c stubs.c trueemu.c \
	visual.c

sublibdir = ${libdir}/ggi/display
