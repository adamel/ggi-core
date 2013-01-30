AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.filter.tile"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libtile.la

libtile_la_SOURCES = filter.c

EXTRA_DIST = EXPSYMS man.txt

MAINTAINERCLEANFILES = Makefile.in
