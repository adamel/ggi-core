INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

inputlib_LTLIBRARIES = spaceorb.la

spaceorb_la_SOURCES = input.c
spaceorb_la_LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
