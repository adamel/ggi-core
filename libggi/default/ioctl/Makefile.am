AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.default.ioctl"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libioctl_la_LIBADD =

noinst_LTLIBRARIES = libioctl.la

libioctl_la_SOURCES = box.c copybox.c line.c visual.c

EXTRA_DIST = EXPSYMS ioctllib.h
