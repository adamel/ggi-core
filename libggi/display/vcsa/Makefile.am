AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.vcsa"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libvcsa_la_LIBADD =

noinst_LTLIBRARIES = libvcsa.la

libvcsa_la_SOURCES = color.c draw.c listener.c mode.c visual.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
