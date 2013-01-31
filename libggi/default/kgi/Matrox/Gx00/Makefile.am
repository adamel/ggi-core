AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.kgi.Matrox.Gx00"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libGx00_la_LIBADD =

noinst_LTLIBRARIES = libGx00.la

libGx00_la_SOURCES = visual.c box.c line.c gc.c gtext.c

EXTRA_DIST = EXPSYMS Gx00.h Gx00_accel.h

MAINTAINERCLEANFILES = Makefile.in
