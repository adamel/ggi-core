INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
keymap_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

filterlib_LTLIBRARIES = keymap.la

keymap_la_SOURCES = filter.c
keymap_la_LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

filterlibdir = ${libdir}/ggi/filter

EXTRA_DIST = EXPSYMS
