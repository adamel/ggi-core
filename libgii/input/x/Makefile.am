INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${X_CFLAGS}

inputlib_LTLIBRARIES = x.la

x_la_SOURCES = input.c xev.c
x_la_LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS
x_la_LIBADD =  ${X_LIBS} -lX11

inputlibdir = ${libdir}/ggi/input
