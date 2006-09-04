AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.ipc"'
INCLUDES = -I${top_builddir}/include -I${top_srcdir}/include
libipc_la_LIBADD = $(NETLIBS)

noinst_LTLIBRARIES = libipc.la

libipc_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS man.txt

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

