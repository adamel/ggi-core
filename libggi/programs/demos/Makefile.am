INCLUDES = -I${top_srcdir}/include ${extra_includes}
LDADD = ${top_builddir}/ggi/libggi.la

SUBDIRS = warp-ggi

# findleaks.c showaccel2.c tunemode.c
noinst_PROGRAMS = demo flying_ggis pageflip saver shmdemo \
	slimy stars textdemo cube3d

# -lgg is needed for ggUSleep()
demo_LDADD =  ${top_builddir}/ggi/libggi.la -lgg
flying_ggis_LDADD = ${top_builddir}/ggi/libggi.la -lm
saver_LDADD = ${top_builddir}/ggi/libggi.la -lgg -lm
slimy_LDADD = ${top_builddir}/ggi/libggi.la -lm
stars_LDADD = ${top_builddir}/ggi/libggi.la -lgg -lm
cube3d_LDADD = ${top_builddir}/ggi/libggi.la -lgg -lm
textdemo_LDADD =  ${top_builddir}/ggi/libggi.la -lgg
shmdemo_LDADD   = ${top_builddir}/ggi/libggi.la -lgii -lgg
