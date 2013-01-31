AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.color"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libcolor_la_LIBADD = -lm

noinst_LTLIBRARIES = libcolor.la

libcolor_la_SOURCES = color.c pack.c gamma.c visual.c

EXTRA_DIST = EXPSYMS color.h

MAINTAINERCLEANFILES = Makefile.in
