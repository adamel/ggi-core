INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la

# findleaks.c showaccel2.c tunemode.c
noinst_PROGRAMS = checkmode showaccel showaccel2 findleaks speed \
	consistency structs

# -lgg is needed for ggUSleep() and ggCurTime()
showaccel_LDADD =  ${top_builddir}/ggi/libggi.la -lgg

EXTRA_DIST = speed.sh
