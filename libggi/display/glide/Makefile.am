INCLUDES = -I${top_srcdir}/include
glide_la_LIBADD = ${top_builddir}/ggi/libggi.la -lglide2x -lm
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = glide.la

glide_la_SOURCES = box.c fb.c gtext.c line.c mode.c pixel.c visual.c

sublibdir = ${libdir}/ggi/display
