SUBDIRS = 

AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = ${top_builddir}/ggi/libggi.la

EXTRA_PROGRAMS =
man_MANS =
noinst_PROGRAMS = mansync

EXTRA_DIST = $(man_MANS)

MAINTAINERCLEANFILES = Makefile.in
