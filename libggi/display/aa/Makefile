# $Id$
# -----------------------------------------------------------------------------
#
#	Copyright (C) 1997 by The GGI Project
#
# -----------------------------------------------------------------------------
#
#	This program is free software; you can redistribute it and/or modify
#	it under the terms of the GNU Library General Public License as 
#	published by the Free Software Foundation; either version 2, or 
#	(at your option) any later version.
#
#	You should have received a copy of the GNU Library General Public 
#	License	along with this program; see the file COPYING.LGPL .  
#	If not, write to the Free Software Foundation, 675 Mass Ave, 
#	Cambridge, MA 02139, USA.
#
# ----------------------------------------------------------------------------

include $(CONFLEVEL)/rules/defs

# Define this if you have an libaa.so installed
#AALIB=-laa
# Or this if you also need libslang
#AALIB=-laa -lslang

SOURCES= visual.c mode.c events.c color.c

#INCS=-I$(strip $(word 1,$(wildcard /usr/X11*/include /usr/openwin/include)))

ifeq ($(OS),Linux)
SHLIBLDLIBS=-L/usr/X11R6/lib -L/usr/X11/lib -lX11 -lgpm -lcurses
else
ifeq ($(OS),OSF1)
SHLIBLDLIBS=-lX11 -lcurses
endif
endif

ifeq ($(AALIB),)
SOURCES += libaa.c
else
SHLIBLDLIBS += $(AALIB)
endif

SUBLIB=$(DIR)

include $(LIBGGI_TOPLEVEL)/Makerules

ifdef $(AALIB)
else
libaa.o:
	ln -sfn /usr/local/lib/libaa.a libaa.o
endif
