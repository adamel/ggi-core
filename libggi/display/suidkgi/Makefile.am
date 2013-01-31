AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.suidkgi"'
AM_CPPFLAGS += -DLINUX_SUID
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libsuidkgi_la_LIBADD = suidkgi.o

noinst_LTLIBRARIES = libsuidkgi.la

libsuidkgi_la_SOURCES = mode.c suidbridge.c visual.c

libsublibdir = $(libdir)/$(ggi_subdir)/display

EXTRA_DIST = EXPSYMS clut.inc font.inc \
	ibm-cp437.08x08.inc ibm-cp437.08x14.inc ibm-cp437.09x16.inc \
	ibm-cp437.inc suidhook.h

MAINTAINERCLEANFILES = Makefile.in
