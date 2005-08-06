AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.linux_kbd"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
linux_kbd_la_LIBADD = ${top_builddir}/gii/libgii.la \
	${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = inputX.la

inputX_la_SOURCES = input.c linkey.c
inputX_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS linkey.h
