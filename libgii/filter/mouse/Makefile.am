INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

filterlib_LTLIBRARIES = mouse.la

mouse_la_SOURCES = filter.c
mouse_la_LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

filterlibdir = ${libdir}/ggi/filter
