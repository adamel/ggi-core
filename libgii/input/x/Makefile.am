AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.x"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}\
	 ${X_CFLAGS}
libx_la_LIBADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

noinst_LTLIBRARIES = libx.la

libx_la_SOURCES = input.c xwin.c xev.c

EXTRA_DIST = EXPSYMS xev.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

