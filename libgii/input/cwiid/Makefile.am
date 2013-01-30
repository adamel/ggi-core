AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.cwiid"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libcwiid_la_LIBADD = -lcwiid

noinst_LTLIBRARIES = libcwiid.la

libcwiid_la_SOURCES = input.c eventparse.c key.c

EXTRA_DIST = EXPSYMS ggi_cwiid.h man.txt

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
