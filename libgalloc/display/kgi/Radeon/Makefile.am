AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgalloc.display.kgi.Radeon"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
kgi_Radeon_galloc_la_LIBADD = $(top_builddir)/galloc/libggigalloc.la -lggi -lgg
kgi_Radeon_galloc_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
	-avoid-version -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = kgi_Radeon_galloc.la

kgi_Radeon_galloc_la_SOURCES = init.c funcs.c haslist.c

sublibdir = $(libdir)/$(ggi_subdir)/galloc/display

EXTRA_DIST = EXPSYMS kgi_Radeon_galloc.h

MAINTAINERCLEANFILES = Makefile.in
