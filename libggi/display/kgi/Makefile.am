AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.kgi"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libkgi_la_LIBADD =

noinst_LTLIBRARIES = libkgi.la

libkgi_la_SOURCES = mode.c visual.c kgi.c color.c accel.c

kgiconfdir = $(sysconfdir)/$(ggi_subdir)/targets
kgiconf_DATA = kgi.conf

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
