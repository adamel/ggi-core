AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.filter.tcp"'
INCLUDES  = -I$(top_srcdir)/input/tcp -I$(top_srcdir)/include \
	-I$(top_builddir)/include $(extra_includes)
tcp_la_LIBADD = $(top_builddir)/gii/libgii.la $(top_builddir)/gg/libgg.la \
	$(SELECTLIBS) $(NETLIBS)

filterlib_LTLIBRARIES = tcp.la

tcp_la_SOURCES = filter.c $(top_builddir)/filter/tcp/libtcp.c
$(top_builddir)/filter/tcp/libtcp.c:
	rm -f $(top_builddir)/filter/tcp/libtcp.c
	ln -s $(top_srcdir)/input/tcp/libtcp.c $(top_builddir)/filter/tcp/libtcp.c
$(top_srcdir)/filter/tcp/libtcp.c:

tcp_la_LDFLAGS = $(extra_libraries) -module -no-undefined \
	-avoid-version -export-symbols $(srcdir)/EXPSYMS

filterlibdir = $(libdir)/${ggi_subdir}/filter

EXTRA_DIST = EXPSYMS

CLEANFILES = libtcp.c
MAINTAINERCLEANFILES = Makefile.in

