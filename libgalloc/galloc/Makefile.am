INCLUDES = -DBUILDING_LIBGALLOC -I$(top_srcdir)/include $(extra_includes)
libgalloc_la_LIBADD = $(top_builddir)/mmutil/libmmutil.la -lggi -lgg

lib_LTLIBRARIES = libgalloc.la

libgalloc_la_SOURCES = init.c galloc.c utils.c compound.c tag.c stubs.c \
                       templates.c rescmp.c

libgalloc_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
