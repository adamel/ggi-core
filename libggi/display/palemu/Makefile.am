INCLUDES = -I${top_srcdir}/include
palemu_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = palemu.la

palemu_la_SOURCES = color.c draw.c frames.c mode.c palemu.c text.c visual.c

sublibdir = ${libdir}/ggi/display
