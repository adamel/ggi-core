INCLUDES = -I$(top_srcdir)/include $(extra_includes)
tele_la_LIBADD = $(top_builddir)/ggi/libggi.la -lgii -lgg $(bsdsock_libs)
tele_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

# bin_PROGRAMS = ggiteleserver
# ggiteleserver_SOURCES = teleserver.c
# ggiteleserver_LDADD = $(top_builddir)/ggi/libggi.la libtele.a

sublib_LTLIBRARIES = tele.la

tele_la_SOURCES = box.c color.c draw.c events.c mode.c text.c visual.c \
	libtele.c

sublibdir = $(libdir)/ggi/display

EXTRA_DIST = EXPSYMS libtele.h teleserver.c Makefile.server
