INCLUDES = -I${top_srcdir}/include
svgalib_la_LIBADD = ${top_builddir}/ggi/libggi.la -lvga
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = svgalib.la

svgalib_la_SOURCES = box.c color.c hline.c mode.c pixel.c visual.c vline.c

sublibdir = ${libdir}/ggi/display
