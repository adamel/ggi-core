INCLUDES = -I$(top_srcdir)/include $(extra_includes)
directx_la_LIBADD = $(top_builddir)/ggi/libggi.la -lgg \
        -lddraw -ldxguid -lgdi32
directx_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = directx.la

directx_la_SOURCES = ddinit.c line.c mode.c pixel.c visual.c

sublibdir = $(libdir)/ggi/display

EXTRA_DIST = EXPSYMS ddinit.h
