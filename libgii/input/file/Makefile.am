AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.file"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libfile_la_LIBADD = $(SELECTLIBS)

noinst_LTLIBRARIES = libfile.la

libfile_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS man.txt

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
