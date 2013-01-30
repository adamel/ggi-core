AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgii.input.cocoa"'
AM_CPPFLAGS += -I${top_builddir}/include
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@
AM_CPPFLAGS += -no-cpp-precomp
AM_CPPFLAGS += -I/System/Library/Frameworks

noinst_LTLIBRARIES = libcocoa.la

libcocoa_la_SOURCES = input.m cocoa.m
libcocoa_la_LDFLAGS = -framework ApplicationServices \
		-framework Cocoa

EXTRA_DIST = EXPSYMS keysyms.h cocoa.h

MAINTAINERCLEANFILES = Makefile.in
