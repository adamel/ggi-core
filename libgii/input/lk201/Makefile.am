AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.lk201"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
lk201_la_LIBADD = ${top_builddir}/gii/libgii.la \
	${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = lk201.la

lk201_la_SOURCES = input.c
lk201_la_LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS keytable.dat keysymShift.dat

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

