INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
cocoa_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = cocoa.la

cocoa_la_SOURCES = input.m cocoa.m
cocoa_la_LDFLAGS = ${extra_libraries} -module -avoid-version \
		-export-symbols ${srcdir}/EXPSYMS \
		-Xlinker -framework -Xlinker ApplicationServices \
		-Xlinker -framework -Xlinker Cocoa


inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS keysyms.h cocoa.h

AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.cocoa"' -no-cpp-precomp -I/System/Library/Frameworks

MAINTAINERCLEANFILES = Makefile.in

