INCLUDES = -I${top_srcdir}/include ${extra_includes} -DLINUX_SUID
suidkgi_la_LIBADD = ${top_builddir}/ggi/libggi.la -lgii -lgg suidkgi.o
suidkgi_la_LDFLAGS = ${extra_libraries} -module -avoid-version \
	-export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = suidkgi.la

suidkgi_la_SOURCES = mode.c suidbridge.c visual.c

sublibdir = ${libdir}/ggi/display

EXTRA_DIST = EXPSYMS
