AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.linux_mouse"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
linux_mouse_la_LIBADD = ${top_builddir}/gii/libgii.la \
	${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = linux_mouse.la

linux_mouse_la_SOURCES = input.c
linux_mouse_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS man.txt

MAINTAINERCLEANFILES = Makefile.in

