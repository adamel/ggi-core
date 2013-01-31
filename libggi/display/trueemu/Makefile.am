AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.trueemu"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libtrueemu_la_LIBADD = -lgii -lgg

noinst_LTLIBRARIES = libtrueemu.la

libtrueemu_la_SOURCES = blit24.c blit32.c frames.c mode.c stubs.c trueemu.c \
	visual.c

EXTRA_DIST = EXPSYMS genblit.c

MAINTAINERCLEANFILES = Makefile.in
