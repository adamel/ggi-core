AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.vgagl"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libvgagl_la_LIBADD = -lvga -lvgagl

noinst_LTLIBRARIES = libvgagl.la

libvgagl_la_SOURCES = box.c fillscreen.c hline.c pixel.c visual.c vline.c

EXTRA_DIST = EXPSYMS vgaglvis.h

MAINTAINERCLEANFILES = Makefile.in
