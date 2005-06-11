builtins_libs     =
builtins_sources  =
builtins_includes =

include $(srcdir)/builtins.am

AM_CPPFLAGS = -DBUILDING_LIBGII -DDEBUG_NAMESPACE='"libgii"'
INCLUDES  = -I$(top_srcdir)/include -I$(top_srcdir)/gg \
		-I$(top_builddir)/include $(builtins_includes) $(extra_includes)

libgii_la_LIBADD = $(top_builddir)/gg/libgg.la $(SELECTLIBS) $(builtins_libs)
lib_LTLIBRARIES = libgii.la

#libgii_la_SOURCES = dl.c gii.c init.c unix.c builtins.c $(builtins_sources)
libgii_la_SOURCES = gii3.c select.c builtins.c $(builtins_sources)
libgii_la_LDFLAGS = $(extra_libraries) -version-info 2:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

CLEANFILES = $(builtins_sources)
DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

