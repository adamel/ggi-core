AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.text32"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libtext_32_la_LIBADD =

noinst_LTLIBRARIES = libtext_32.la

libtext_32_la_SOURCES = color.c gtext.c pixel.c pixela.c visual.c

EXTRA_DIST = EXPSYMS t32lib.h

MAINTAINERCLEANFILES = Makefile.in
