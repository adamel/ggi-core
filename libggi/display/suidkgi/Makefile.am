INCLUDES = -I${top_srcdir}/include ${extra_includes} -DLINUX_SUID
suidkgi_la_LIBADD = ${top_builddir}/ggi/libggi.la suidkgi.o
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = suidkgi.la

suidkgi_la_SOURCES = mode.c suidbridge.c visual.c

sublibdir = ${libdir}/ggi/display
