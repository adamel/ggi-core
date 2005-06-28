# multiple AUTOMAKE_OPTIONS lines only confuses automake 1.6
AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = ${TOPLEVELSUBDIRS}

DIST_SUBDIRS = include gg gii input filter regress demos doc m4 dist

giiconfdatadir = ${sysconfdir}/${ggi_subdir}
giiconfdata_DATA = libgii.conf

DISTCLEANFILES = libgii.conf Makefile config.status config.log \
	.libs stamp-h1 genlibtool.cache
MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in genlibtool

EXTRA_DIST = ChangeLog.1999 ChangeLog FAQ INSTALL.autoconf \
	autogen.sh checkversion.sh genlibtool genlibtool.in
