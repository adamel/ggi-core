AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.filter.save"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
save_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

filterlib_LTLIBRARIES = save.la

save_la_SOURCES = filter.c
save_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

filterlibdir = ${libdir}/${ggi_subdir}/filter

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in

