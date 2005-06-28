AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = mmutil galloc include display demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = galloc.conf

DISTCLEANFILES = galloc.conf Makefile config.status config.log \
	.libs stamp-h1 genlibtool.cache

EXTRA_DIST = autogen.sh checkversion.sh genlibtool.in genlibtool

MAINTAINERCLEANFILES = Makefile.in config.h.in aclocal.m4 acinclude.m4 \
	configure genlibtool
