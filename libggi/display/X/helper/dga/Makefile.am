AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.X.dga"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += $(X_CFLAGS)
AM_CPPFLAGS += @AM_CPPFLAGS@

libhelper_x_dga_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS) $(x_helper_xf86dga_libs)

noinst_LTLIBRARIES = libhelper_x_dga.la

libhelper_x_dga_la_SOURCES = dga.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
