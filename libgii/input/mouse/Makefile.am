AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.mouse"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
mouse_la_LIBADD = ${top_builddir}/gii/libgii.la \
		${top_builddir}/gg/libgg.la $(SELECTLIBS)

inputlib_LTLIBRARIES = mouse.la

mouse_la_SOURCES = input.c packetparse.c
mouse_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
			-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS mouse.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

