AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgalloc.display.fbdev"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
fbdev_galloc_la_LIBADD = $(top_builddir)/galloc/libggigalloc.la
fbdev_galloc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = fbdev_galloc.la

fbdev_galloc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/$(ggi_subdir)/galloc/display

EXTRA_DIST = EXPSYMS fbdevgalloc.h

MAINTAINERCLEANFILES = Makefile.in
