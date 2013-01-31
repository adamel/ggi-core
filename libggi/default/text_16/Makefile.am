AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.text16"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libtext_16_la_LIBADD =

noinst_LTLIBRARIES = libtext_16.la

libtext_16_la_SOURCES = color.c gtext.c pixel.c pixela.c visual.c

EXTRA_DIST = EXPSYMS t16lib.h

MAINTAINERCLEANFILES = Makefile.in
