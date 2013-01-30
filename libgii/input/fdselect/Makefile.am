AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.fdselect"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libfdselect.la

libfdselect_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS man.txt

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
