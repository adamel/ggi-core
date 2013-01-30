AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.filter.save"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libsave.la

libsave_la_SOURCES = filter.c

EXTRA_DIST = EXPSYMS man.txt

MAINTAINERCLEANFILES = Makefile.in

