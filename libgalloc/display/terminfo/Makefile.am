AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgalloc.display.terminfo"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(terminfo_CFLAGS)

libterminfo_galloc_la_LIBADD = $(terminfo_LIBS)
noinst_LTLIBRARIES = libterminfo_galloc.la

libterminfo_galloc_la_SOURCES = init.c funcs.c

EXTRA_DIST = EXPSYMS terminfogalloc.h

MAINTAINERCLEANFILES = Makefile.in
