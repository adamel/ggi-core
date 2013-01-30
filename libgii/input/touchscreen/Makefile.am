AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.touchscreen"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libzaurus.la

libzaurus_la_SOURCES = zaurus.c common.c

EXTRA_DIST = EXPSYMS common.h

MAINTAINERCLEANFILES = Makefile.in
