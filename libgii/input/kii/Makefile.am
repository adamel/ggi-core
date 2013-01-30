AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.kii"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libkii.la

libkii_la_SOURCES = input.c kii.c

EXTRA_DIST = EXPSYMS kii.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
