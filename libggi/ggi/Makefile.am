INCLUDES = -I${top_srcdir}/include ${extra_includes}

lib_LTLIBRARIES = libggi.la

libggi_la_SOURCES = db.c dl.c events.c gc.c init.c internal.c mode.c stubs.c \
		visual.c unix.c
libggi_la_LDFLAGS = ${extra_libraries} -version-info 2:0
libggi_la_LIBADD = -lgii -lgg

EXTRA_DIST = EXPSYMS
