
INCLUDES = -I${top_srcdir}/include

lib_LTLIBRARIES = libgg.la
libgg_la_SOURCES = conf.c debug.c dl.c parse.c misc.c init.c ${MUTEXSRC}

EXTRA_libgg_la_SOURCES = intlock.c ptlock.c

libgg_la_LIBADD = ${THREADLIBS}

# Work around a bug in the stupid automake
libgg.la: $(libgg_la_OBJECTS) $(MUTEXOBJ) $(libgg_la_DEPENDENCIES)
	$(LINK) -rpath $(libdir) $(libgg_la_LDFLAGS) $(libgg_la_OBJECTS) $(MUTEXOBJ) $(libgg_la_LIBADD) $(LIBS)
