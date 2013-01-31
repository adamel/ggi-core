AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.stubs"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libstubs_la_LIBADD =

noinst_LTLIBRARIES = libstubs.la

libstubs_la_SOURCES = box.c copybox.c crossblit.c fillscreen.c gtext.c hline.c \
	 line.c pixel.c visual.c vline.c 

EXTRA_DIST = EXPSYMS stublib.h

MAINTAINERCLEANFILES = Makefile.in
