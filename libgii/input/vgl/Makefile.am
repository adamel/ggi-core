AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.vgl"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libvgl_la_LIBADD = -lvgl

noinst_LTLIBRARIES = libvgl.la

libvgl_la_SOURCES = key2event.c input.c

EXTRA_DIST = EXPSYMS keycodes.h input-vgl.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
