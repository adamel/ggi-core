INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

inputlib_LTLIBRARIES = pcjoy.la

pcjoy_la_SOURCES = input.c
pcjoy_la_LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
