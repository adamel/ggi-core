INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

lib_LTLIBRARIES = mouse.la

mouse_la_SOURCES = filter.c
mouse_la_LDFLAGS = -export-symbols ${srcdir}/EXPSYMS

libdir = $(prefix)/lib/ggi/filter
