INCLUDES = -I${top_srcdir}/include
terminfo_la_LIBADD = ${top_builddir}/ggi/libggi.la -lncurses
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = terminfo.la

terminfo_la_SOURCES = color.c events.c mode.c visual.c

sublibdir = ${libdir}/ggi/display
