AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.quartz"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@
AM_CPPFLAGS += -no-cpp-precomp
AM_CPPFLAGS += -I/System/Library/Frameworks

libquartz_la_LIBADD =

noinst_LTLIBRARIES = libquartz.la

libquartz_la_SOURCES = color.c gc.c listener.c mode.c visual.c
libquartz_la_LDFLAGS = -framework ApplicationServices \
		-framework Carbon

EXTRA_DIST = EXPSYMS quartz.h

MAINTAINERCLEANFILES = Makefile.in
