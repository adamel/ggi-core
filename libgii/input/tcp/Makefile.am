AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.tcp"'
INCLUDES  = -I$(top_srcdir)/include -I$(top_builddir)/include $(extra_includes)
tcp_la_LIBADD = $(top_builddir)/gii/libgii.la $(top_builddir)/gg/libgg.la \
	$(SELECTLIBS) $(NETLIBS)

inputlib_LTLIBRARIES = tcp.la

tcp_la_SOURCES = input.c libtcp.c
tcp_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
	-avoid-version -export-symbols $(srcdir)/EXPSYMS

inputlibdir = $(libdir)/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS libtcp.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

