AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.linear_24"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

liblinear_24_la_LIBADD =

noinst_LTLIBRARIES = liblinear_24.la

liblinear_24_la_SOURCES = box.c crossblit.c copybox.c hline.c pixel.c pixela.c \
	visual.c vline.c

EXTRA_DIST = EXPSYMS lin24lib.h

MAINTAINERCLEANFILES = Makefile.in
