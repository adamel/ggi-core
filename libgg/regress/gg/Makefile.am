EXTRA_PROGRAMS =
man_MANS =
noinst_PROGRAMS = config init iter lock parsetarget snprintf time

AM_CPPFLAGS = -I${top_builddir}/include -I${top_srcdir}/include \
        -I${top_builddir} ${X_CFLAGS} @AM_CPPFLAGS@

EXTRA_DIST = $(man_MANS)

MAINTAINERCLEANFILES = Makefile.in

LIBGG = ${top_builddir}/gg/libgg.la

LDADD = ${LIBGG} ${GGDLLIBS}
