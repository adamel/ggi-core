AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.touchscreen"'
INCLUDES  = -I. -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
zaurus_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = zaurus.la

zaurus_la_SOURCES = zaurus.c common.c
zaurus_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
        -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in

