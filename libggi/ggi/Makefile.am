INCLUDES = -I${top_srcdir}/include

lib_LTLIBRARIES = libggi.la

libggi_la_SOURCES = db.c dl.c events.c gc.c init.c internal.c mode.c stubs.c \
		visual.c
libggi_la_LDFLAGS = -version-info 2:0
libggi_la_LIBADD = -lgii -lgg
