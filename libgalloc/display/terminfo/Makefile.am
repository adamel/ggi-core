INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(terminfo_CFLAGS)
terminfo_galloc_la_LIBADD = $(top_builddir)/galloc/libgalloc.la \
	$(terminfo_LIBS) $(terminfo_EXTRA_LIBS)
terminfo_galloc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = terminfo_galloc.la

terminfo_galloc_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/ggi/galloc/display

EXTRA_DIST = EXPSYMS terminfogalloc.h
