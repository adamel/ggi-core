AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.X.evi"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

libhelper_x_evi_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)

noinst_LTLIBRARIES = libhelper_x_evi.la

libhelper_x_evi_la_SOURCES = evi.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
