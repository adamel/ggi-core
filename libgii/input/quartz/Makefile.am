INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
quartz_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = quartz.la

quartz_la_SOURCES = event.c input.c quartz.c
quartz_la_LDFLAGS = ${extra_libraries} -module -avoid-version \
		-export-symbols ${srcdir}/EXPSYMS \
		-Xlinker -framework -Xlinker ApplicationServices \
		-Xlinker -framework -Xlinker Carbon


inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS keysyms.h man.txt quartz.h
AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.quartz"' -no-cpp-precomp -I/System/Library/Frameworks

MAINTAINERCLEANFILES = Makefile.in

