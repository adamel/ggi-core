AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.aa"'
INCLUDES = -I${top_builddir}/include -I${top_srcdir}/include

# Use  libgaa name to avoid conflict with libaa.la provided
# by libaa. The conflict confuses libtool.
libgaa_la_LIBADD = -laa

noinst_LTLIBRARIES = libgaa.la

libgaa_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
