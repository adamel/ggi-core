INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

inputlib_LTLIBRARIES = linux_joy.la

linux_joy_la_SOURCES = input.c
linux_joy_la_LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
