AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.filter.keytrans"'
INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
keytrans_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

filterlib_LTLIBRARIES = keytrans.la

keytrans_la_SOURCES = filter.c
keytrans_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

giiconfdatadir = ${sysconfdir}/${ggi_subdir}/filter
giiconfdata_DATA = keytrans

filterlibdir = ${libdir}/${ggi_subdir}/filter

EXTRA_DIST = EXPSYMS keytrans

MAINTAINERCLEANFILES = Makefile.in
