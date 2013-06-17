AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.tele"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

bin_PROGRAMS = ggiteleserver

ggiteleserver_SOURCES = ${top_builddir}/programs/util/ggiteleserver/libtele.c teleserver.c
ggiteleserver_LDADD = $(top_builddir)/ggi/libggi.la -lgii -lgg $(bsdsock_libs)

EXTRA_DIST = teleserver.c

${top_builddir}/programs/util/ggiteleserver/libtele.c: ${top_builddir}/programs/util/ggiteleserver/libtele.h
	rm -f ${top_builddir}/programs/util/ggiteleserver/libtele.c
	$(LN_S) ${top_srcdir}/display/tele/libtele.c ${top_builddir}/programs/util/ggiteleserver/libtele.c

${top_builddir}/programs/util/ggiteleserver/libtele.h:
	rm -f ${top_builddir}/programs/util/ggiteleserver/libtele.h
	$(LN_S) ${top_srcdir}/display/tele/libtele.h ${top_builddir}/programs/util/ggiteleserver/libtele.h

CLEANFILES = libtele.c libtele.h
MAINTAINERCLEANFILES = Makefile.in
