INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}\
	 ${X_CFLAGS}
xwin_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la \
	${X_LIBS} -lX11 ${X_EXTRA_LIBS}

inputlib_LTLIBRARIES = xwin.la

xwin_la_SOURCES = input.c xev.c
xwin_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

xev.c:	../x/xev.c ../x/xev.h
	rm -f xev.c
	ln -s ../x/xev.c .
	rm -f xev.h
	ln -s ../x/xev.h .

# Workaround for Darwin
xev.lo:
	rm -f xev.lo
	ln -s ../x/xev.lo .

EXTRA_DIST = EXPSYMS
