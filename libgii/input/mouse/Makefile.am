INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

inputlib_LTLIBRARIES = mouse.la

mouse_la_SOURCES = input.c packetparse.c
mouse_la_LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
