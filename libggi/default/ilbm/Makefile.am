AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.ilbm"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libilbm_la_LIBADD =

noinst_LTLIBRARIES = libilbm.la

libilbm_la_SOURCES = pixel.c pixela.c visual.c

EXTRA_DIST = EXPSYMS ilbmlib.h

MAINTAINERCLEANFILES = Makefile.in
