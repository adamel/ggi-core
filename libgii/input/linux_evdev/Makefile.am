AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.linux_evdev"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}
linux_evdev_la_LIBADD = ${top_builddir}/gii/libgii.la ${top_builddir}/gg/libgg.la

inputlib_LTLIBRARIES = linux_evdev.la

linux_evdev_la_SOURCES = eventparse.c key.c input.c
linux_evdev_la_LDFLAGS = ${extra_libraries} -module -avoid-version -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS linux_evdev.h‹

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

