INCLUDES = -I${top_srcdir}/include
terminfo_la_LIBADD = ${top_builddir}/ggi/libggi.la -lncurses
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = terminfo.la

terminfo_la_SOURCES = color.c input.c mode.c visual.c ncurses.c

sublibdir = ${libdir}/ggi/display
