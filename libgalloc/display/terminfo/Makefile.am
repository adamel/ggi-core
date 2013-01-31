AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgalloc.display.terminfo"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(terminfo_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

libterminfo_galloc_la_LIBADD = $(terminfo_LIBS)
noinst_LTLIBRARIES = libterminfo_galloc.la

libterminfo_galloc_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS terminfogalloc.h

MAINTAINERCLEANFILES = Makefile.in
