AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.quartz"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@
AM_CPPFLAGS += -no-cpp-precomp
AM_CPPFLAGS += -I/System/Library/Frameworks

noinst_LTLIBRARIES = libquartz.la

libquartz_la_SOURCES = event.c input.c quartz.c
libquartz_la_LDFLAGS = -framework ApplicationServices \
		-framework Carbon

EXTRA_DIST = EXPSYMS keysyms.h man.txt quartz.h

MAINTAINERCLEANFILES = Makefile.in
