EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
noinst_PROGRAMS = demo filter

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include -I${top_builddir}

LIBGII = ../gii/libgii.la
demo_LDADD = ${LIBGII}
filter_LDADD = ${LIBGII}
mhub_LDADD = ${LIBGII}

xsendbut_INCLUDES = ${X_CFLAGS}
xsendbut_LDADD = ${X_LIBS} -lX11
