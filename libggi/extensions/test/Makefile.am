AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_PROGRAMS = exttest1

exttest1_SOURCES = exttest1.c test1.c test2.c

exttest1_LDADD = ${top_builddir}/ggi/libggi.la

EXTRA_DIST = test1.h test2.h

MAINTAINERCLEANFILES = Makefile.in
