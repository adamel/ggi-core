INCLUDES = -DBUILDING_LIBGALLOC -I$(top_srcdir)/include $(extra_includes)
libggigalloc_la_LIBADD = $(top_builddir)/mmutil/libmmutil.la -lggi -lgg

lib_LTLIBRARIES = libggigalloc.la

libggigalloc_la_SOURCES = compound.c init.c galloc.c rescmp.c stubs.c \
		storage.c templates.c tag.c taggroup.c utils.c

libggigalloc_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
