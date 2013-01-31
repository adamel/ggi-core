AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.linvtsw"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@
# We want the getpgid() prototype
AM_CPPFLAGS += -D_XOPEN_SOURCE
AM_CPPFLAGS += -D_XOPEN_SOURCE_EXTENDED

liblinvtsw_la_LIBADD =

noinst_LTLIBRARIES = liblinvtsw.la

liblinvtsw_la_SOURCES = visual.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
