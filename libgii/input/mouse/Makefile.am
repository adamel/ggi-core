AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.mouse"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libmouse_la_LIBADD = $(SELECTLIBS)

noinst_LTLIBRARIES = libmouse.la

libmouse_la_SOURCES = input.c packetparse.c

EXTRA_DIST = EXPSYMS man.txt mouse.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
