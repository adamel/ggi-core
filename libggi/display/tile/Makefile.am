AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.tile"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libtile_la_LIBADD = -lgii -lgg

noinst_LTLIBRARIES = libtile.la

libtile_la_SOURCES = color.c frames.c line.c mode.c stubs.c visual.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
