# multiple AUTOMAKE_OPTIONS lines only confuses automake 1.6
AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = ${TOPLEVELSUBDIRS}

DIST_SUBDIRS = include lib gg gii input filter regress demos doc m4 dist

giiconfdatadir = ${sysconfdir}/${ggi_subdir}
giiconfdata_DATA = libgii.conf

DISTCLEANFILES = libgii.conf

EXTRA_DIST = ChangeLog.1999 ChangeLog FAQ INSTALL.autoconf \
	autogen.sh checkversion.sh genlibtool genlibtool.in
