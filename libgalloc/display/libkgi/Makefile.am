AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgalloc.display.libkgi"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
libkgi_galloc_la_LIBADD = $(top_builddir)/galloc/libggigalloc.la
libkgi_galloc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = libkgi_galloc.la

libkgi_galloc_la_SOURCES = init.c callback.c funcs.c

sublibdir = $(libdir)/$(ggi_subdir)/galloc/display

EXTRA_DIST = EXPSYMS libkgigalloc.h

MAINTAINERCLEANFILES = Makefile.in
