AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.null"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
null_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = null.la

null_la_SOURCES = input.c
null_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

