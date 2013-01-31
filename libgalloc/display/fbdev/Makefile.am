AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgalloc.display.fbdev"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libfbdev_galloc_la_LIBADD =
noinst_LTLIBRARIES = libfbdev_galloc.la

libfbdev_galloc_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS fbdevgalloc.h

MAINTAINERCLEANFILES = Makefile.in
