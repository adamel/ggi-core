INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include

lib_LTLIBRARIES = linux_kbd.la

linux_kbd_la_SOURCES = input.c linkey.c
linux_kbd_la_LDFLAGS = -export-symbols ${srcdir}/EXPSYMS

libdir = $(prefix)/lib/ggi/input
