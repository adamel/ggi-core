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

DLLDIR=$(shell pwd)/dll

MFLAGS=DLLDIR=$(DLLDIR)

SUBDIRS=stubs text_16 text_32 linear_1 linear_4 linear_8 linear_15 linear_16 linear_24 linear_32

ifeq ($(OS),Linux)
SUBDIRS += linmm_banked
endif

ifeq ($(OS),Linux)
SUBDIRS += ramdac gamma ioctl
else
SUBDIRS +=
endif

include $(LIBGGI_TOPLEVEL)/Makerules

install::
ifeq ($(OS),IRIX)
	mkdir -p $(INST_DLL)/default
	cp -f $(DLLDIR)/*.$(DLLEXT) $(INST_DLL)/default
else
ifeq ($(OS),AIX)
	mkdir -p $(INST_DLL)/default
	cp -f $(DLLDIR)/*.$(DLLEXT) $(INST_DLL)/default
else
	install -d $(INST_DLL)/default
	install $(DLLDIR)/*.$(DLLEXT) $(INST_DLL)/default
endif
endif
