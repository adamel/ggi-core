AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.ipaq_touchscreen"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

ipaq_touchscreen_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = ipaq_touchscreen.la

ipaq_touchscreen_la_SOURCES = input.c
ipaq_touchscreen_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in

