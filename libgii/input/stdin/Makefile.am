INCLUDES = -I$(top_srcdir)/include -I$(top_srcdir)/../libggi/include

lib_LTLIBRARIES = stdin.la

stdin_la_SOURCES = input.c
stdin_la_LDFLAGS = -export-symbols ${srcdir}/EXPSYMS

libdir = $(prefix)/lib/ggi/input
