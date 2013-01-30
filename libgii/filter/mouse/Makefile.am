AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.filter.mouse"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libfiltermouse_la_LIBADD = -lm

noinst_LTLIBRARIES = libfiltermouse.la

libfiltermouse_la_SOURCES = filter.c

giiconfdatadir = ${sysconfdir}/${ggi_subdir}/filter
giiconfdata_DATA = mouse

EXTRA_DIST = EXPSYMS man.txt mouse

MAINTAINERCLEANFILES = Makefile.in

