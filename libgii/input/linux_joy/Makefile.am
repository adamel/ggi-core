AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.linux_joy"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = liblinux_joy.la

liblinux_joy_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
