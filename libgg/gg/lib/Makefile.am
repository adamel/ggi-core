
AM_CPPFLAGS = -I$(top_builddir)/include -I$(top_srcdir)/include \
	$(extra_includes) @AM_CPPFLAGS@ -DBUILDING_LIBGG
libreplace_la_LIBADD = $(LTLIBOBJS)

noinst_LTLIBRARIES = libreplace.la

libreplace_la_SOURCES =

libreplace_la_LDFLAGS = -static $(extra_libraries)

EXTRA_DIST = gai_strerror.c getopt.c memcmp.c shm_win32.c snprintf.c strtoul.c

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in
