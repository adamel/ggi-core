AUTOMAKE_OPTIONS = foreign

SUBDIRS = gg include input filter demos

INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

lib_LTLIBRARIES = libgii.la

libgii_la_SOURCES = gii.c dl.c init.c

giiconfdatadir = @gii_confdir@
giiconfdata_DATA = libgii.conf

ABSOLUTE_TOPDIR = `pwd`
libgii_la_LIBADD = -L${ABSOLUTE_TOPDIR}/gg/.libs -lgg @GIIDLLIBS@
