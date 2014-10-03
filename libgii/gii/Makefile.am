builtins_libs     =
builtins_flags    =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBGII
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libgii_la_LIBADD = $(builtins_libs) -lgg $(SELECTLIBS)
lib_LTLIBRARIES = libgii.la

libgii_la_SOURCES = builtins.c gii.c gii-internal.h select.c
BUILT_SOURCES = $(top_builddir)/gii/builtins.inc
libgii_la_LDFLAGS = $(AM_LDFLAGS) $(extra_libraries) $(builtins_flags) \
	-version-info 2:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MOSTLYCLEANFILES = builtins.inc
DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

$(top_builddir)/gii/builtins.inc: $(top_srcdir)/libgii.conf.in
	$(SED) -n -e '/^[.]/d;/@DLLEXT[@]/d;s/\(.*\)/\"\1\",/;p' \
	>$@ <$(top_srcdir)/libgii.conf.in
