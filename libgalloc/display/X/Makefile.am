AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgalloc.display.X"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

libX_galloc_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
noinst_LTLIBRARIES = libX_galloc.la

libX_galloc_la_SOURCES = init.c funcs.c haslist.c

EXTRA_DIST = EXPSYMS xgalloc.h

MAINTAINERCLEANFILES = Makefile.in
