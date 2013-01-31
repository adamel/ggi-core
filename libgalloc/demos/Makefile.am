AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = $(top_builddir)/galloc/libggigalloc.la -lggi -lgii -lgg

noinst_PROGRAMS = galloctest target_check rm_test

MAINTAINERCLEANFILES = Makefile.in
