INCLUDES = -I${top_srcdir}/include
kgi_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = kgi.la

kgi_la_SOURCES = mode.c events.c visual.c

sublibdir = ${libdir}/ggi/display
