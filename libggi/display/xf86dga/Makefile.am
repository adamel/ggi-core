INCLUDES = -I${top_srcdir}/include ${extra_includes} ${X_CFLAGS}
xf86dga_la_LIBADD = ${top_builddir}/ggi/libggi.la ${X_LIBS} -lX11 -lXext \
	-lXxf86dga -lXxf86vm
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = xf86dga.la

xf86dga_la_SOURCES = color.c mode.c visual.c

sublibdir = ${libdir}/ggi/display
