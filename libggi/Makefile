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

# Do NOT change this, it is used to find the path to libggi.conf in
# the binary library.
TAG1=TaG1

VERSION=$(shell cat ./.version)
SOMAJOR=$(shell cat ./.version | cut -d. -f1)
SOMINOR=$(shell cat ./.version | cut -d. -f2-)
SHLIBGGI=libggi.$(DLLEXT).$(SOMAJOR).$(SOMINOR)
SONAME=libggi.$(DLLEXT).$(SOMAJOR)
LIBGGI=libggi.$(DLLEXT)
BINNAME=libggi-$(SOMAJOR).$(SOMINOR)
LIBGGICONF=libggi.conf
PATCHLIB=patchlib
PATCHLIBOBJS=patchlib.o
TARBALL=$(BINNAME)-bin.tar
BINPACKAGE=$(BINNAME).install
FINDDLLS=find $(BINNAME)/ -name \*.$(DLLEXT) -path \*dll/\*
BUILDINGDLL=YES

SUBDIRS=extensions display default

SOURCES=init.c events.c mode.c gc.c stubs.c conf.c dl.c visual.c debug.c db.c

LIBGGI_TOPLEVEL=$(shell pwd)
TOPLEVEL=$(shell cd ../../ ; pwd)
CONFLEVEL=$(TOPLEVEL)/config

include $(CONFLEVEL)/rules/defs

#ifeq (${OS},Linux)
#SUBDIRS+= vendor
#endif

MFLAGS += GGILIBS=$(GGILIBS)

# make config the default target if no configuration file exists

ifeq (.config,$(wildcard .config))
include .config
else
default-target: config
endif

include Makerules

ifeq ($(OS),OSF1)
define _SHLIBLDFLAGS
$(_SHLIBLDLIBS) $(SHLIBLDFLAGS) $($(OS)SHLIBLDFLAGS:-Wl,-hidden= )
endef
endif

$(LIBGGICONF):: templates/$(LIBGGICONF).templ
	cat templates/$(LIBGGICONF).templ | sed -e "s|CONFDIR|$(CONFDIR)|g" -e "s|GGIDIR|$(PREFIX)/lib/ggi|g" -e "s|DLLEXT|$(DLLEXT)|g" > $(LIBGGICONF)

$(SHLIBGGI):: $(SHLIBOBJECTS)
ifndef HOST_LIBGGI_RULE
	$(SHLIBLINKER) $(_SHLIBLDFLAGS) -o $@ $(SHLIBOBJECTS)
	rm -f $(SONAME) libggi.$(DLLEXT)
	ln -s $@ $(SONAME)
	ln -s $@ libggi.$(DLLEXT)
else
	$(HOST_LIBGGI_RULE)
endif

install::
	$(MKDIRTREE) $(INST_CONFIG)
	rm -rf $(INST_INCLUDE)/*.h $(INST_INCLUDE)/internal
	$(MKDIRTREE) $(INST_INCLUDE)/internal/libggi
	$(INSTALL) libggi.conf $(INST_CONFIG)
	$(INSTALL) $(SHLIBGGI) $(INST_LIB)
	ln -sf $(SHLIBGGI)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggi.$(DLLEXT)
	$(INSTALL) -m 0644 ../../include/ggi/*.h $(INST_INCLUDE)
	$(INSTALL) -m 0644 include/ggi/*.h $(INST_INCLUDE)
	$(INSTALL) -m 0644 include/*.h $(INST_INCLUDE)/internal/libggi
	$(LDCONFIG)

bindist::
	rm -rf $(BINNAME)
	ln -s . $(BINNAME)
	cp ../../doc/COPYING.LGPL COPYING
	strip `$(FINDDLLS)` $(SHLIBGGI)
	tar -cvf $(TARBALL) $(BINNAME)/COPYING $(BINNAME)/.version \
		$(BINNAME)/libggi.conf \
		$(BINNAME)/templates/libggi.conf.templ $(BINNAME)/$(SHLIBGGI) \
		`$(FINDDLLS)` $(BINNAME)/include/ggi/*.h \
		$(BINNAME)/man/*.* $(BINNAME)/patchlib \
		$(BINNAME)/scripts/doinstall $(BINNAME)/ggiinstall
	gzip $(TARBALL)
	rm -f $(BINNAME) COPYING
	cat bindist.head | sed -e "s|VERSION|$(VERSION)|g" > $(BINPACKAGE) 
	cat $(TARBALL).gz >> $(BINPACKAGE)
	chmod +x $(BINPACKAGE)

.PHONY:	demos

demos:
	$(MAKE) -C demos $(MFLAGS)

.config:
	./scripts/configure

config:
	./scripts/configure
