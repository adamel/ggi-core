AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.linux_kbd"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
linux_kbd_la_LIBADD = ${top_builddir}/gii/libgii.la \
	${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = linux_kbd.la

linux_kbd_la_SOURCES = input.c linkey.c
linux_kbd_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input

EXTRA_DIST = EXPSYMS linkey.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

