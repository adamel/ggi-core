AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgalloc.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)
X_galloc_la_LIBADD = $(top_builddir)/galloc/libggigalloc.la \
	$(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
X_galloc_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = X_galloc.la

X_galloc_la_SOURCES = init.c funcs.c sprite.c misc.c buffer.c \
			bob.c window.c frame.c renderer.c

sublibdir = $(libdir)/$(ggi_subdir)/galloc/display

EXTRA_DIST = EXPSYMS xgalloc.h

MAINTAINERCLEANFILES = Makefile.in
