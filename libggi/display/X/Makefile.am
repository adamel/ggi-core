INCLUDES = -I${top_srcdir}/include -I${top_srcdir}/../libgii/include ${X_CFLAGS}
X_la_LIBADD = ${top_builddir}/ggi/libggi.la ${X_LIBS} -lX11 -lXext
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = X.la

X_la_SOURCES = visual.c mode.c color.c

sublibdir = ${libdir}/ggi/display
