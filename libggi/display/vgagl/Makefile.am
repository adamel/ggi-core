INCLUDES = -I${top_srcdir}/include
vgagl_la_LIBADD = ${top_builddir}/ggi/libggi.la -lvga -lvgagl
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = vgagl.la

vgagl_la_SOURCES = box.c fillscreen.c hline.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/display
