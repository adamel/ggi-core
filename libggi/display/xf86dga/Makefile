# $Id$

SHLIBSRC=visual.c mode.c events.c color.c libXxf86dga.c libXxf86vm.c 

SUBLIB=$(DIR)

include $(LIBGGI_TOPLEVEL)/Makerules
SHLIBLDLIBS=-L/usr/X11R6/lib -lX11 -lXt -lXext

libXxf86dga.o:
	ln -sfn /usr/X11R6/lib/libXxf86dga.a libXxf86dga.o

libXxf86vm.o:
	ln -sfn /usr/X11R6/lib/libXxf86vm.a libXxf86vm.o
