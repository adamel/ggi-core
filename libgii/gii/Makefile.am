AM_CPPFLAGS = -DBUILDING_LIBGII -DDEBUG_NAMESPACE='"libgii"'
INCLUDES  = -I$(top_srcdir)/include -I$(top_srcdir)/gg \
		-I$(top_builddir)/include -I$(srcdir)/builtins $(extra_includes)

builtins_libs    =
builtins_sources =

include $(srcdir)/builtins/builtins.am

libgii_la_LIBADD = $(top_builddir)/gg/libgg.la $(SELECTLIBS) $(builtins_libs)
lib_LTLIBRARIES = libgii.la

libgii_la_SOURCES = dl.c gii.c init.c unix.c builtins.c $(builtins_sources)
libgii_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

