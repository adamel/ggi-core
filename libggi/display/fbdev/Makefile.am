INCLUDES = -I${top_srcdir}/include
fbdev_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = fbdev.la

fbdev_la_SOURCES = visual.c mode.c pan.c color.c

sublibdir = ${libdir}/ggi/display
