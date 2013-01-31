SUBDIRS = @TESTSUBDIRS@

AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.regress"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

DIST_SUBDIRS = display.aa display.mansync display.palemu \
		display.quartz display.tile display.trueemu \
		display.x

LDADD = ${top_builddir}/ggi/libggi.la

get_LDADD =   ${top_builddir}/ggi/libggi.la -lgii
input_LDADD = ${top_builddir}/ggi/libggi.la -lgii
triple_int_LDADD = ${top_builddir}/ggi/libggi.la -lgg

EXTRA_PROGRAMS =
man_MANS =
noinst_PROGRAMS = clip2d init init-static input mapcolor mode pixfmt \
		triple-int get

EXTRA_DIST = $(man_MANS) testsuite.inc.c clipdb.inc.c

MAINTAINERCLEANFILES = Makefile.in

init_static_LDFLAGS = -static
init_static_SOURCES = init.c
