INCLUDES = -I${top_srcdir}/include
sub_la_LIBADD = ${top_builddir}/ggi/libggi.la
LDFLAGS = -sublib -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = sub.la

sub_la_SOURCES = mode.c stubs.c visual.c

sublibdir = ${libdir}/ggi/display
