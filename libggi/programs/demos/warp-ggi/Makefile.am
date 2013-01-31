AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = ${top_builddir}/ggi/libggi.la -lgii -lgg -lm

noinst_PROGRAMS = warp

warp_SOURCES = color.c dowarp.c main.c readpcx.c readtga.c

EXTRA_DIST = rawpict.h warp.h

MAINTAINERCLEANFILES = Makefile.in
