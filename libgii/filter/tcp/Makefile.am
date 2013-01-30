AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.filter.tcp"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I$(top_srcdir)/input/tcp
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libfiltertcp_la_LIBADD = $(SELECTLIBS)

noinst_LTLIBRARIES = libfiltertcp.la

libfiltertcp_la_SOURCES = filter.c

EXTRA_DIST = EXPSYMS man.txt

CLEANFILES = libtcp.c
MAINTAINERCLEANFILES = Makefile.in

