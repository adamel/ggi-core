INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

inputlib_LTLIBRARIES = linux_kbd.la

linux_kbd_la_SOURCES = input.c linkey.c
linux_kbd_la_LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/ggi/input
