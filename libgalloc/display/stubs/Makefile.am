AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgalloc.display.stubs"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
stubs_galloc_la_LIBADD = $(top_builddir)/galloc/libggigalloc.la -lggi -lgg
stubs_galloc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = stubs_galloc.la

stubs_galloc_la_SOURCES = init.c funcs.c haslist.c

sublibdir = $(libdir)/$(ggi_subdir)/galloc/display

EXTRA_DIST = EXPSYMS stubsgalloc.h

MAINTAINERCLEANFILES = Makefile.in
