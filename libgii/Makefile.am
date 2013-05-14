ACLOCAL_AMFLAGS = -I m4

SUBDIRS = include input filter gii input-shared filter-shared regress demos doc m4 dist

giiconfdatadir = ${sysconfdir}/${ggi_subdir}
giiconfdata_DATA = ${gii_conffile}

DISTCLEANFILES = libgii.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 \
	Makefile.in config.h.in

EXTRA_DIST = ChangeLog.1999 ChangeLog FAQ INSTALL.autoconf \
	autogen.sh checkversion.sh
