INCLUDES = -I$(top_srcdir)/include $(extra_includes)
lin_vtsw_la_LIBADD = $(top_builddir)/ggi/libggi.la -lgg
lin_vtsw_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = lin_vtsw.la

# We want the getpgid() prototype
AM_CPPFLAGS = -D_XOPEN_SOURCE -D_XOPEN_SOURCE_EXTENDED

lin_vtsw_la_SOURCES = visual.c

sublibdir = $(libdir)/ggi/display

EXTRA_DIST = EXPSYMS
