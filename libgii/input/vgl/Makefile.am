AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.vgl"'
INCLUDES  = -I$(top_srcdir)/include -I$(top_builddir)/include $(extra_includes)
vgl_la_LIBADD = $(top_builddir)/gii/libgii.la $(top_builddir)/gg/libgg.la -lvgl

inputlib_LTLIBRARIES = vgl.la

vgl_la_SOURCES = key2event.c input.c
vgl_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

inputlibdir = $(libdir)/ggi/input

EXTRA_DIST = EXPSYMS keycodes.h input-vgl.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

