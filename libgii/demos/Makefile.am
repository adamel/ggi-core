EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
noinst_PROGRAMS = demo inputinfo filter

INCLUDES = -I${top_builddir}/include -I${top_srcdir}/include \
	-I${top_builddir} ${X_CFLAGS}

LIBGII = ${top_builddir}/gii/libgii.la

LDADD = ${LIBGII}

xsendbut_LDADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

EXTRA_DIST = mhub.txt xsendbut.txt

MAINTAINERCLEANFILES = Makefile.in
