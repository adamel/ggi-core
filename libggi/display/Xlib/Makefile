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

SOURCES= visual.c mode.c events.c color.c pixel.c line.c vline.c hline.c box.c fillscreen.c gtext.c

INCS=-I$(strip $(word 1,$(wildcard /usr/X11*/include /usr/openwin/include /usr/include/X11)))

ifneq ($(OS),OpenBSD)
SHLIBLDLIBS=-L/usr/X11R6/lib -lX11 -lXt -lXext
endif

SUBLIB=$(DIR)

include $(LIBGGI_TOPLEVEL)/Makerules

