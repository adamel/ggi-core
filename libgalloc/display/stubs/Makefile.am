AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgalloc.display.stubs"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libstubs_galloc_la_LIBADD =
noinst_LTLIBRARIES = libstubs_galloc.la

libstubs_galloc_la_SOURCES = init.c funcs.c haslist.c

EXTRA_DIST = EXPSYMS stubsgalloc.h

MAINTAINERCLEANFILES = Makefile.in
