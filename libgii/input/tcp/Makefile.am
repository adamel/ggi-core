AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.tcp"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I$(top_srcdir)/input/tcp
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libtcpconv_la_LIBADD = $(NETLIBS)
EXTRA_LTLIBRARIES = libtcpconv.la

libtcpconv_la_SOURCES = libtcp.c

libtcp_la_LIBADD = $(SELECTLIBS)

noinst_LTLIBRARIES = @TCPCONV@ libtcp.la

libtcp_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS libtcp.h man.txt

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
