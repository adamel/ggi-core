EXTRA_PROGRAMS =
man_MANS =
noinst_PROGRAMS = parsetarget

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
        -I${top_builddir} ${extra_includes} ${X_CFLAGS}

EXTRA_DIST = $(man_MANS) common.inc.c

LIBGG = ${top_builddir}/gg/libgg.la

parsetarget_LDADD = ${LIBGG} ${GGDLLIBS}
