SUBDIRS = internal

giiincludedir = ${includedir}/ggi
giiinclude_HEADERS = errors.h gg.h system.h events.h keyboard.h gii.h

DISTCLEANFILES = system.h

system.h: Makefile
	echo '#ifndef _GGI_SYSTEM_H' > $@
	echo '#define _GGI_SYSTEM_H' >> $@
	${CPP} -I${top_builddir} ${top_srcdir}/gg/gsysinc.h | grep include >> $@
	echo '/* Basic integer types */' >> $@
	${CPP} -I${top_builddir} ${top_srcdir}/gg/gsystd.h | grep typedef >> $@
	echo '/* Basic defines */' >> $@
	${CPP} -I${top_builddir} ${top_srcdir}/gg/gsysdef.h | grep define >> $@
	echo '#endif /* _GGI_SYSTEM_H */' >> $@
