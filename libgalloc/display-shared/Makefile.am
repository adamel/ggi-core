displaydir=$(top_builddir)/display
displaylibdir=${libdir}/${ggi_subdir}/galloc/display

EXTRA_LTLIBRARIES = fbdev_galloc.la \
		kgi_Radeon_galloc.la libkgi_galloc.la \
		stubs_galloc.la terminfo_galloc.la \
		X_galloc.la

displaylib_LTLIBRARIES = @DISPLAYMODULES@


libggigalloc = ${top_builddir}/galloc/libggigalloc.la


fbdev_galloc_la_LIBADD = ${displaydir}/fbdev/libfbdev_galloc.la ${libggigalloc}
fbdev_galloc_la_SOURCES =
fbdev_galloc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/fbdev/EXPSYMS

kgi_Radeon_galloc_la_LIBADD = ${displaydir}/kgi/Radeon/libkgi_Radeon_galloc.la ${libggigalloc}
kgi_Radeon_galloc_la_SOURCES =
kgi_Radeon_galloc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/kgi/Radeon/EXPSYMS

libkgi_galloc_la_LIBADD = ${displaydir}/libkgi/liblibkgi_galloc.la ${libggigalloc}
libkgi_galloc_la_SOURCES =
libkgi_galloc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/libkgi/EXPSYMS

stubs_galloc_la_LIBADD = ${displaydir}/stubs/libstubs_galloc.la ${libggigalloc}
stubs_galloc_la_SOURCES =
stubs_galloc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/stubs/EXPSYMS

terminfo_galloc_la_LIBADD = ${displaydir}/terminfo/libterminfo_galloc.la ${libggigalloc}
terminfo_galloc_la_SOURCES =
terminfo_galloc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/terminfo/EXPSYMS

X_galloc_la_LIBADD = ${displaydir}/X/libX_galloc.la ${libggigalloc}
X_galloc_la_SOURCES =
X_galloc_la_LDFLAGS = -rpath ${displaylibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/display/X/EXPSYMS

