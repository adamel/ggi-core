INCLUDES = -I${top_srcdir}/include
LDADD = ${top_builddir}/ggi/libggi.la

SUBDIRS = monitest titler vr warp-ggi

# findleaks.c showaccel2.c tunemode.c
noinst_PROGRAMS = checkmode demo dots flying_ggis giidemo inputdump \
	mandel pageflip rds saver shmdemo showaccel slimy speed stars \
	subdemo te_demo testpattern textdemo

saver_LDADD = ${top_builddir}/ggi/libggi.la -lm
dots_LDADD  = ${top_builddir}/ggi/libggi.la -lm
stars_LDADD = ${top_builddir}/ggi/libggi.la -lm
slimy_LDADD = ${top_builddir}/ggi/libggi.la -lm
flying_ggis_LDADD = ${top_builddir}/ggi/libggi.la -lm

shmdemo_LDADD   = ${top_builddir}/ggi/libggi.la -lgii
giidemo_LDADD   = ${top_builddir}/ggi/libggi.la -lgii
inputdump_LDADD = ${top_builddir}/ggi/libggi.la -lgii
