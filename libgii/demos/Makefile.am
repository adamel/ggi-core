EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
man_MANS = mhub.1
noinst_PROGRAMS = demo filter cpuinfo tasksched

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
	-I${top_builddir} ${extra_includes} ${X_CFLAGS}

LIBGII = ${top_builddir}/gii/libgii.la
LIBGG = ${top_builddir}/gg/libgg.la

LDADD = ${THREADLIBS}


demo_LDADD = ${LIBGII}
filter_LDADD = ${LIBGII}
mhub_LDADD = ${LIBGII}
cpuinfo_LDADD = ${LIBGG}
tasksched_LDADD = ${LIBGG}

xsendbut_LDADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

EXTRA_DIST = $(man_MANS)
