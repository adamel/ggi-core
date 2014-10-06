EXTRA_PROGRAMS =
man_MANS =
noinst_PROGRAMS = evtimestamp init

if REGRESS_STATIC
noinst_PROGRAMS += init-static
endif

AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += -I${top_builddir}
AM_CPPFLAGS += ${X_CFLAGS}
AM_CPPFLAGS += @AM_CPPFLAGS@

EXTRA_DIST = $(man_MANS)

MAINTAINERCLEANFILES = Makefile.in

LIBGII = ${top_builddir}/gii/libgii.la

LDADD = ${LIBGII} -lgg

init_static_LDFLAGS = -static
init_static_SOURCES = init.c
