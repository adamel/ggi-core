INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

inputlib_LTLIBRARIES = linux_mouse.la

linux_mouse_la_SOURCES = input.c
linux_mouse_la_LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
