EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
man_MANS = mhub.1
noinst_PROGRAMS = demo filter

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes} \
	-I${top_builddir} ${X_CFLAGS}

LIBGII = ../gii/libgii.la
demo_LDADD = ${LIBGII}
filter_LDADD = ${LIBGII}
mhub_LDADD = ${LIBGII}

xsendbut_LDADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS}
