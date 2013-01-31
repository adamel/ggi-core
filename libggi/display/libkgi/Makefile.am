AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.libkgi"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libkgilib_la_LIBADD = -lgalloc

noinst_LTLIBRARIES = libkgilib.la

libkgilib_la_SOURCES = visual.c gcops.c drawops.c

kgilibconfdir = $(sysconfdir)/$(ggi_subdir)/targets
kgilibconf_DATA = libkgi.conf

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
