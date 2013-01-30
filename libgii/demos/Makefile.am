EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
noinst_PROGRAMS = demo inputinfo filter

AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += -I${top_builddir}
AM_CPPFLAGS += ${X_CFLAGS}
AM_CPPFLAGS += @AM_CPPFLAGS@

LIBGII = ${top_builddir}/gii/libgii.la

LDADD = ${LIBGII}

xsendbut_LDADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

EXTRA_DIST = mhub.txt xsendbut.txt

MAINTAINERCLEANFILES = Makefile.in
