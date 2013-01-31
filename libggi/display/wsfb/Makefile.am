AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.wsfb"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libwsfb_la_LIBADD =

noinst_LTLIBRARIES = libwsfb.la

libwsfb_la_SOURCES = mode.c visual.c #draw.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
