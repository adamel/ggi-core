AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggi.display.palemu"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libpalemu_la_LIBADD = -lgii -lgg

noinst_LTLIBRARIES = libpalemu.la

libpalemu_la_SOURCES = color.c draw.c frames.c mode.c monotext.c \
		palemu.c text.c visual.c

EXTRA_DIST = EXPSYMS font_data.h

MAINTAINERCLEANFILES = Makefile.in
