INCLUDES = -I${top_srcdir}/include
LDADD = ${top_builddir}/ggi/libggi.la

SUBDIRS = monitest titler vr warp-ggi

# findleaks.c showaccel2.c tunemode.c
noinst_PROGRAMS = checkmode demo dots flying_ggis giidemo inputdump \
	mandel pageflip rds saver shmdemo showaccel slimy speed stars \
	subdemo te_demo testpattern textdemo

# -lgg is needed for ggUSleep()
demo_LDADD =  ${top_builddir}/ggi/libggi.la -lgg
dots_LDADD  = ${top_builddir}/ggi/libggi.la -lgg -lm
flying_ggis_LDADD = ${top_builddir}/ggi/libggi.la -lm
saver_LDADD = ${top_builddir}/ggi/libggi.la -lgg -lm
slimy_LDADD = ${top_builddir}/ggi/libggi.la -lm
stars_LDADD = ${top_builddir}/ggi/libggi.la -lgg -lm
textdemo_LDADD =  ${top_builddir}/ggi/libggi.la -lgg

shmdemo_LDADD   = ${top_builddir}/ggi/libggi.la -lgii
giidemo_LDADD   = ${top_builddir}/ggi/libggi.la -lgii
inputdump_LDADD = ${top_builddir}/ggi/libggi.la -lgii
