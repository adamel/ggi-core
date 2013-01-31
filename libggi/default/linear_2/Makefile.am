AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.linear_2"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

liblinear_2_la_LIBADD =

noinst_LTLIBRARIES = liblinear_2.la

liblinear_2_la_SOURCES = color.c hline.c pixel.c pixela.c \
	visual.c vline.c

EXTRA_DIST = EXPSYMS lin2lib.h

MAINTAINERCLEANFILES = Makefile.in
