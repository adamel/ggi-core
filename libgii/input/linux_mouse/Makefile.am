INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

lib_LTLIBRARIES = linux_mouse.la

linux_mouse_la_SOURCES = input.c
linux_mouse_la_LDFLAGS = -export-symbols ${srcdir}/EXPSYMS

libdir = $(prefix)/lib/ggi/input
