EXTRA_PROGRAMS = mhub xsendbut
bin_PROGRAMS = @DEMOS@
man_MANS = mhub.1
noinst_PROGRAMS = demo filter cpuinfo

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include \
	-I${top_builddir} ${extra_includes} ${X_CFLAGS}

LIBGII = ${top_builddir}/gii/libgii.la
demo_LDADD = ${LIBGII} ${top_builddir}/gg/libgg.la $(SELECTLIBS)
filter_LDADD = ${LIBGII} ${top_builddir}/gg/libgg.la $(SELECTLIBS)
mhub_LDADD = ${LIBGII} ${top_builddir}/gg/libgg.la $(SELECTLIBS)
cpuinfo_LDADD = ${top_builddir}/gg/libgg.la

xsendbut_LDADD = ${X_LIBS} -lX11 ${X_EXTRA_LIBS}

EXTRA_DIST = $(man_MANS)
