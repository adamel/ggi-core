INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

inputlib_LTLIBRARIES = linux_mouse.la

linux_mouse_la_SOURCES = input.c
linux_mouse_la_LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
