INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = iplanar_2p.la

iplanar_2p_la_SOURCES = pixel.c visual.c

sublibdir = ${libdir}/ggi/default
