AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.xwin"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}\
	${X_CFLAGS}
xwin_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la \
	${X_LIBS} -lX11 ${X_EXTRA_LIBS}

inputlib_LTLIBRARIES = xwin.la

xwin_la_SOURCES = input.c ${top_builddir}/input/xwin/xev.c
xwin_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

${top_builddir}/input/xwin/xev.c: ${top_builddir}/input/xwin/xev.h
	rm -f ${top_builddir}/input/xwin/xev.c
	ln -s ${top_srcdir}/input/x/xev.c ${top_builddir}/input/xwin/xev.c
${top_builddir}/input/xwin/xev.h:
	rm -f ${top_builddir}/input/xwin/xev.h
	ln -s ${top_srcdir}/input/x/xev.h ${top_builddir}/input/xwin/xev.h

EXTRA_DIST = EXPSYMS

CLEANFILES = xev.c xev.h
MAINTAINERCLEANFILES = Makefile.in

