AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.terminfo"'
INCLUDES = -I${top_builddir}/include -I${top_srcdir}/include

noinst_LTLIBRARIES = libterminfo.la

libterminfo_la_SOURCES = input.c
libterminfo_la_LDFLAGS = $(terminfolibs)

EXTRA_DIST = EXPSYMS

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
