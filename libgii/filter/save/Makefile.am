INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

filterlib_LTLIBRARIES = save.la

save_la_SOURCES = filter.c
save_la_LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

filterlibdir = ${libdir}/ggi/filter
