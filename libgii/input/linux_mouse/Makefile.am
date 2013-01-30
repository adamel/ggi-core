AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.linux_mouse"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

noinst_LTLIBRARIES = liblinux_mouse.la

liblinux_mouse_la_SOURCES = input.c

EXTRA_DIST = EXPSYMS man.txt

MAINTAINERCLEANFILES = Makefile.in
