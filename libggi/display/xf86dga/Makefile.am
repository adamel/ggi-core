INCLUDES = -I${top_srcdir}/include ${extra_includes} ${X_CFLAGS}
xf86dga_la_LIBADD = ${top_builddir}/ggi/libggi.la ${X_LIBS} -lX11 -lXext \
	${X_EXTRA_LIBS} ${xf86dga_libs}
LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = xf86dga.la

xf86dga_la_SOURCES = color.c mode.c visual.c ${xf86dga_extra}

EXTRA_xf86dga_la_SOURCES = XF86DGA.c XF86VMode.c

sublibdir = ${libdir}/ggi/display

xf86dga.la: $(xf86dga_la_OBJECTS) ${xf86dga_extraobj} $(xf86dga_la_DEPENDENCIES)
	$(LINK) -rpath $(sublibdir) $(xf86dga_la_LDFLAGS) \
	$(xf86dga_la_OBJECTS) ${xf86dga_extraobj} $(xf86dga_la_LIBADD) $(LIBS)
