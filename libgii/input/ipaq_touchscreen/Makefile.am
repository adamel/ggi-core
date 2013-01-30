AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.ipaq_touchscreen"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libipaq_touchscreen.la

libipaq_touchscreen_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
