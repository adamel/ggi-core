bin_PROGRAMS = @DEMOS@
noinst_PROGRAMS = config cpuinfo scope tasksched api

AM_CPPFLAGS = -I${top_builddir}/include -I${top_srcdir}/include \
	-I${top_builddir} @AM_CPPFLAGS@

LIBGG = ${top_builddir}/gg/libgg.la

cpuinfo_LDADD = ${LIBGG}
tasksched_LDADD = ${LIBGG}
scope_LDADD = ${LIBGG}
config_LDADD = ${LIBGG}
api_LDADD = ${LIBGG}

EXTRA_PROGRAMS =

MAINTAINERCLEANFILES = Makefile.in
