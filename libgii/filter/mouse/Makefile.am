AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.filter.mouse"'
INCLUDES = -I${top_builddir}/include -I${top_srcdir}/include

libfiltermouse_la_LIBADD = -lm

noinst_LTLIBRARIES = libfiltermouse.la

libfiltermouse_la_SOURCES = filter.c

giiconfdatadir = ${sysconfdir}/${ggi_subdir}/filter
giiconfdata_DATA = mouse

EXTRA_DIST = EXPSYMS man.txt mouse

MAINTAINERCLEANFILES = Makefile.in

