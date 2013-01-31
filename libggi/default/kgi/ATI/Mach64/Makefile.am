AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.kgi.ATI.Mach64"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libmach64_la_LIBADD =

noinst_LTLIBRARIES = libmach64.la

libmach64_la_SOURCES = visual.c box.c line.c gc.c

EXTRA_DIST = EXPSYMS mach64_accel.h

MAINTAINERCLEANFILES = Makefile.in
