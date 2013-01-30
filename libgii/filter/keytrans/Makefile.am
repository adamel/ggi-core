AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.filter.keytrans"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = libkeytrans.la

libkeytrans_la_SOURCES = filter.c

giiconfdatadir = ${sysconfdir}/${ggi_subdir}/filter
giiconfdata_DATA = keytrans

EXTRA_DIST = EXPSYMS keytrans man.txt

MAINTAINERCLEANFILES = Makefile.in
