AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.filter.mouse"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
mouse_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la -lm

filterlib_LTLIBRARIES = mouse.la

mouse_la_SOURCES = filter.c
mouse_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

giiconfdatadir = ${sysconfdir}/${ggi_subdir}/filter
giiconfdata_DATA = mouse

filterlibdir = ${libdir}/${ggi_subdir}/filter

EXTRA_DIST = EXPSYMS mouse

MAINTAINERCLEANFILES = Makefile.in

