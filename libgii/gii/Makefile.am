INCLUDES = -DBUILDING_LIBGII -I$(top_srcdir)/include -I$(top_srcdir)/gg \
	-I$(top_builddir)/include $(extra_includes)
libgii_la_LIBADD = $(top_builddir)/gg/libgg.la $(SELECTLIBS)

lib_LTLIBRARIES = libgii.la

libgii_la_SOURCES = dl.c gii.c init.c unix.c builtins.c
libgii_la_LDFLAGS = $(extra_libraries) -version-info 0:9:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
