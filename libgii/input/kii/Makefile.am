AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.kii"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
kii_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = kii.la

kii_la_SOURCES = input.c kii.c
kii_la_LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS kii.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

