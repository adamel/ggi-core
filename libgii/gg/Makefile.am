INCLUDES = -DBUILDING_LIBGG -I$(top_srcdir)/include -I$(top_builddir)/include \
	$(extra_includes)
libgg_la_LIBADD = $(GGDLLIBS)

lib_LTLIBRARIES = libgg.la

if PTLOCK
mutex_src = ptlock.c
else
if DLPTLOCK
mutex_src = dlptlock.c
else
mutex_src = gglock.c
endif
endif

if MEMDEBUG
memdebug_src = memdebug.c
else
memdebug_src =
endif

## FIXME: Make this more generic!
if OS_DARWIN
extra_src = dl_darwin.c
else
extra_src =
endif

libgg_la_SOURCES = cleanup.c conf.c cpuid.c debug.c dl.c init.c misc.c \
	parse.c $(mutex_src) $(memdebug_src) $(extra_src)

libgg_la_LDFLAGS = $(extra_libraries) -version-info 0:8:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_libgg_la_SOURCES = gglock.c ptlock.c dlptlock.c memdebug.c dl_darwin.c

EXTRA_DIST = EXPSYMS gglock.h plat.h
