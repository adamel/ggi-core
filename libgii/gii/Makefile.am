INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

lib_LTLIBRARIES = libgii.la

libgii_la_SOURCES = gii.c dl.c init.c
libgii_la_LDFLAGS = ${extra_libraries} -version-info 0:1

ABSOLUTE_TOPDIR = `pwd`/..
libgii_la_LIBADD = -L${ABSOLUTE_TOPDIR}/gg/.libs -lgg
