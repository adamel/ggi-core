INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = ${extra_libraries} -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = stubs.la

stubs_la_SOURCES = box.c copybox.c crossblit.c fillscreen.c gtext.c hline.c \
	 line.c pixel.c visual.c vline.c 

sublibdir = ${libdir}/ggi/default
