INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}\
	 ${X_CFLAGS}

inputlib_LTLIBRARIES = xwin.la

xwin_la_SOURCES = input.c xev.c
xwin_la_LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS
xwin_la_LIBADD =  ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

inputlibdir = ${libdir}/ggi/input

xev.c:
	ln -s ../x/xev.c .

xev.lo:
	ln -s ../x/xev.o .
	ln -s ../x/xev.lo .
