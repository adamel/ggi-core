AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBMMUTILS
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libmmutil"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += -I$(top_builddir)/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libmmutil_la_LIBADD = -lm

lib_LTLIBRARIES = libmmutil.la

if MEMDEBUG
memdebug_src = memdebug.c
else
memdebug_src =
endif

libmmutil_la_SOURCES = rm.c mmutil.c bo_match.c bo_idx.c bo_go.c \
       $(memdebug_src)

libmmutil_la_LDFLAGS = $(extra_libraries) -version-info 0:1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_libmmutil_la_SOURCES = memdebug.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
