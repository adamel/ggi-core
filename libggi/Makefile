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
CONFLEVEL=$(LIBGGI_TOPLEVEL)/../../config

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

$(LIBGGICONF):: templates/libggi.conf.templ
	cat templates/libggi.conf.templ | sed -e "s|CONFDIR|$(CONFDIR)|g" -e "s|GGIDIR|$(PREFIX)/lib/ggi|g" -e "s|DLLEXT|$(DLLEXT)|g" > libggi.conf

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
	$(MKDIR) $(INST_CONFIG)
	$(MKDIR) $(INST_LIB)
	$(MKDIR) $(INST_INCLUDE)
	rm -rf $(INST_INCLUDE)/*.h $(INST_INCLUDE)/internal
	$(MKDIR) $(INST_INCLUDE)/internal
	$(MKDIR) $(INST_INCLUDE)/internal/libggi
ifeq ($(OS),IRIX)
	install -F $(INST_CONFIG) libggi.conf
	install -F $(INST_LIB) $(SHLIBGGI)
	ln -sf $(SHLIBGGI)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggi.$(DLLEXT)
	cp -f include/ggi/*.h $(INST_INCLUDE)
	cp -f include/*.h $(INST_INCLUDE)/internal/libggi
	chmod 644 $(INST_INCLUDE)/libggi.h
	ln -sf $(INST_LIB)/ggi /usr/lib$(_IRIX_ARCH)/ggi
	ln -sf $(INST_LIB)/libggi.$(DLLEXT) /usr/lib$(_IRIX_ARCH)/libggi.$(DLLEXT)
	ln -sf $(INST_LIB)/libggi.$(DLLEXT).$(SOMAJOR) /usr/lib$(_IRIX_ARCH)/libggi.$(DLLEXT).$(SOMAJOR)
	ln -sf $(INST_LIB)/libggi.$(DLLEXT).$(SOMAJOR).$(SOMINOR) /usr/lib$(_IRIX_ARCH)/libggi.$(DLLEXT).$(SOMAJOR).$(SOMINOR)
else
	install libggi.conf $(INST_CONFIG)
	install $(SHLIBGGI) $(INST_LIB)
	ln -sf $(SHLIBGGI)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggi.$(DLLEXT)
	install -m 0644 ../../include/ggi/*.h $(INST_INCLUDE)
	install -m 0644 include/ggi/*.h $(INST_INCLUDE)
	install -m 0644 include/*.h $(INST_INCLUDE)/internal/libggi
	$(LDCONFIG)
endif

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
ifeq ($(OS),IRIX)

# for now, create a standard config file for IRIX without KGI target,
# threads or configuration.  

	@echo "PREFIX=/usr/local" > .config
	@echo "CONFDIR=/etc/ggi" >> .config
	@echo "THREADS=no" >> .config
	@echo "DISPLAY_TARGETS=X memory multi " >> .config
	@echo "IRIX configuration created. Now run make."

else

	./scripts/configure

endif
