INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la

SUBDIRS = monitest

noinst_PROGRAMS = inputdump #tunemode

# -lgg is needed for ggUSleep()
inputdump_LDADD = ${top_builddir}/ggi/libggi.la -lgii
