SUBDIRS = $(GGSUBDIRS)

INCLUDES = -DBUILDING_LIBGG -I$(top_srcdir)/include -I$(top_builddir)/include \
	$(extra_includes)
libgg_la_LIBADD = $(GGDLLIBS)


lib_LTLIBRARIES = libgg.la

if PTLOCK
mutex_src = ptlock.c ptsched.c task.c
else
if WIN32LOCK
mutex_src = win32lock.c win32sched.c task.c
else
mutex_src = gglock.c sigsched.c task.c
endif # WIN32LOCK
endif # PTLOCK

if MEMDEBUG
memdebug_src = memdebug.c
else
memdebug_src =
endif

if OS_DARWIN
dl_src = dl_darwin.c
else
if OS_WIN32_MINGW
dl_src = dl_win32.c
else
dl_src =
endif # OS_WIN32_MINGW
endif # OS_DARWIN


if OS_WIN32_MINGW
cleanup_src = cleanup_win32.c
else
cleanup_src = cleanup_stubs.c
endif # OS_WIN32_MINGW


if ARCH_ALPHA
cpuid_src = cpuid_alpha.c
else
if ARCH_IA32
cpuid_src = cpuid_ia32.c
else
if ARCH_PPC
cpuid_src = cpuid_ppc.c
else
if ARCH_SPARC
cpuid_src = cpuid_sparc.c
else
cpuid_src =   # no arch
endif # ARCH_SPARC
endif # ARCH_PPC
endif # ARCH_IA32
endif # ARCH_ALPHA


EXTRA_DIST =

include $(srcdir)/quad/quad.am
if OS_SOLARIS
extra_src = $(quad_src)
GGEXPSYMS = EXPSYMS.quad
else   
extra_src =   
GGEXPSYMS = EXPSYMS
endif # OS_SOLARIS 

libgg_la_SOURCES = cleanup.c conf.c cpuid.c debug.c dl.c init.c misc.c \
	parse.c string.c time.c \
	$(mutex_src) $(memdebug_src) $(cpuid_src) $(extra_src) $(dl_src) \
	$(cleanup_src)

libgg_la_LDFLAGS = $(extra_libraries) -version-info 0:9:0 -no-undefined \
	-export-symbols $(srcdir)/$(GGEXPSYMS)

EXTRA_libgg_la_SOURCES = gglock.c ptlock.c memdebug.c dl_darwin.c \
			cpuid_alpha.c cpuid_ia32.c cpuid_ppc.c cpuid_sparc.c \
			dl_win32.c win32lock.c task.c ptsched.c win32sched.c \
			sigsched.c cleanup_stubs.c cleanup_win32.c

EXTRA_DIST += EXPSYMS EXPSYMS.quad cleanup.h cpuid.h gglock.h \
	misc_win32.c plat.h

DIST_SUBDIRS = ggtick
