INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}\
	 ${X_CFLAGS}
xwin_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la \
	${X_LIBS} -lX11 ${X_EXTRA_LIBS}

inputlib_LTLIBRARIES = xwin.la

xwin_la_SOURCES = input.c xev.c
xwin_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

xev.c:	${srcdir}/../x/xev.c xev.h
	rm -f xev.c
	ln -s ${srcdir}/../x/xev.c .
xev.h: ${srcdir}/../x/xev.h
	rm -f xev.h
	ln -s ${srcdir}/../x/xev.h .

EXTRA_DIST = EXPSYMS
