INCLUDES = -I$(top_srcdir)/include $(extra_includes)
virge_la_LIBADD = $(top_builddir)/ggi/libggi.la -lgg
virge_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = virge.la

virge_la_SOURCES = line.c vline.c hline.c box.c visual.c copybox.c gtext.c

sublibdir = $(libdir)/ggi/default/fbdev/s3

EXTRA_DIST = EXPSYMS
