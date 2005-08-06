AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.x"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}\
	 ${X_CFLAGS}
x_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la \
	 ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

inputlib_LTLIBRARIES = x.la

x_la_SOURCES = input.c xwin.c xev.c
x_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS xev.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

