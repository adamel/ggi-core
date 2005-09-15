AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgalloc.display.X"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes) $(X_CFLAGS)

libX_galloc_la_LIBADD = $(X_LIBS) -lX11 -lXext $(X_EXTRA_LIBS)
noinst_LTLIBRARIES = libX_galloc.la

libX_galloc_la_SOURCES = init.c funcs.c sprite.c misc.c buffer.c \
			bob.c window.c frame.c renderer.c

EXTRA_DIST = EXPSYMS xgalloc.h

MAINTAINERCLEANFILES = Makefile.in
