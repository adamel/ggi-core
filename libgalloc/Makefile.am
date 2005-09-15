AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = mmutil galloc include display demos doc m4

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libgalloc.conf

DISTCLEANFILES = libgalloc.conf config.lt

EXTRA_DIST = autogen.sh checkversion.sh

MAINTAINERCLEANFILES = Makefile.in config.h.in aclocal.m4 acinclude.m4 \
	configure
