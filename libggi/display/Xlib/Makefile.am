INCLUDES = -I${top_srcdir}/include -I${top_srcdir}/../libgii/include ${X_CFLAGS}
Xlib_la_LIBADD = ${top_builddir}/ggi/libggi.la ${X_LIBS} -lX11 -lXext
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = Xlib.la

Xlib_la_SOURCES = box.c color.c fillscreen.c hline.c line.c mode.c pixel.c \
	visual.c vline.c

sublibdir = ${libdir}/ggi/display
