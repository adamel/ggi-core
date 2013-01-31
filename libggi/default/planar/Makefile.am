AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.planar"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libplanar_la_LIBADD =

noinst_LTLIBRARIES = libplanar.la

libplanar_la_SOURCES = pixel.c pixela.c visual.c

EXTRA_DIST = EXPSYMS pllib.h

MAINTAINERCLEANFILES = Makefile.in
