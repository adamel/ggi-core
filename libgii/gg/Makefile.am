INCLUDES = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

lib_LTLIBRARIES = libgg.la
libgg_la_SOURCES = cleanup.c conf.c debug.c dl.c init.c misc.c parse.c \
	${GGEXTRASRC}
libgg_la_LDFLAGS = ${extra_libraries} -version-info 0:1

EXTRA_libgg_la_SOURCES = intlock.c ptlock.c dlptlock.c memdebug.c

libgg_la_LIBADD = ${MUTEXLIBS} ${GGDLLIBS}

# Work around a bug in the stupid automake
libgg.la: $(libgg_la_OBJECTS) $(GGEXTRAOBJ) $(libgg_la_DEPENDENCIES)
	$(LINK) -rpath $(libdir) $(libgg_la_LDFLAGS) $(libgg_la_OBJECTS) \
		$(GGEXTRAOBJ) $(libgg_la_LIBADD) $(LIBS)
