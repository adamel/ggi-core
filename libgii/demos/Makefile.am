EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
noinst_PROGRAMS = demo inputinfo filter cpuinfo tasksched

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
	-I${top_builddir} ${extra_includes} ${X_CFLAGS}

LIBGII = ${top_builddir}/gii/libgii.la
LIBGG = ${top_builddir}/gg/libgg.la

LDADD = ${LIBGII} ${GGDLLIBS}

cpuinfo_LDADD = ${LIBGG} ${GGDLLIBS}
tasksched_LDADD = ${LIBGG} ${GGDLLIBS}

xsendbut_LDADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS} ${GGDLLIBS}

EXTRA_DIST = mhub.txt xsendbut.txt

MAINTAINERCLEANFILES = Makefile.in

