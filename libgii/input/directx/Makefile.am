AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgii.input.directx"'
INCLUDES  = -I${top_srcdir}/include -I${top_builddir}/include ${extra_includes}

dxinput_la_LIBADD = ${top_builddir}/gii/libgii.la \
         -ldinput -lgdi32 -luser32 -lole32

inputlib_LTLIBRARIES = dxinput.la

dxinput_la_SOURCES = input.c di.c dxguid.c
dxinput_la_LDFLAGS = ${extra_libraries} -module -no-undefined -avoid-version \
        -export-symbols ${srcdir}/EXPSYMS

inputlibdir = ${libdir}/${ggi_subdir}/input

EXTRA_DIST = EXPSYMS dxinput.h dxinputkb.h

DISTCLEANFILES = Makefile .deps
MAINTAINERCLEANFILES = Makefile.in

