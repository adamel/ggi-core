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

VERSION=$(shell cat ./.version)
SOMAJOR=$(shell cat ./.version | cut -d. -f1)
SOMINOR=$(shell cat ./.version | cut -d. -f2-)
SHLIB=libggi2d.so.$(SOMAJOR).$(SOMINOR)
SONAME=libggi2d.so.$(SOMAJOR)
BINNAME=libggi2d-$(SOMAJOR).$(SOMINOR)
LIBGGI2DCONF=libggi2d.conf
TARBALL=$(BINNAME)-bin.tar
BINPACKAGE=$(BINNAME).install
FINDDLLS=find $(BINNAME)/ -name \*.so -path \*dll/\*

SUBDIRS=default

SOURCES=main.c gc.c stubs.c debug.c

TOPLEVEL=$(shell pwd)

include $(TOPLEVEL)/rules/defs

ifeq (${ARCH},ix86)
#SUBDIRS+= vendor
endif

MFLAGS += GGILIBS=$(GGILIBS)

# make config the default target if no configuration file exists

ifeq (.config,$(wildcard .config))
include .config
else
default-target: config
endif

include Makerules

$(LIBGGI2DCONF):: templates/libggi2d.conf.templ
	cat templates/libggi2d.conf.templ | sed -e "s|CONFDIR|$(CONFDIR)|g" -e "s|GGIDIR|$(PREFIX)/lib/ggi|g" > libggi2d.conf

install::
	$(MKDIR) $(INST_CONFIG)
	$(MKDIR) $(INST_LIB)
	$(MKDIR) $(INST_INCLUDE)
ifeq ($(OS),IRIX)
	install -F $(INST_CONFIG) libggi2d.conf
	install -F $(INST_LIB) $(SHLIB)
	ln -sf $(SHLIB)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggi2d.so
	cp -f include/ggi/ggi2d.h $(INST_INCLUDE)
	chmod 644 $(INST_INCLUDE)/libggi2d.h
	ln -sf $(INST_LIB)/ggi /usr/lib$(_IRIX_ARCH)/ggi
	ln -sf $(INST_LIB)/libggi2d.so /usr/lib$(_IRIX_ARCH)/libggi2d.so
	ln -sf $(INST_LIB)/libggi2d.so.$(SOMAJOR) /usr/lib$(_IRIX_ARCH)/libggi2d.so.$(SOMAJOR)
	ln -sf $(INST_LIB)/libggi2d.so.$(SOMAJOR).$(SOMINOR) /usr/lib$(_IRIX_ARCH)/libggi2d.so.$(SOMAJOR).$(SOMINOR)
else
	install libggi2d.conf $(INST_CONFIG)
	install $(SHLIB) $(INST_LIB)
	ln -sf $(SHLIB)  $(INST_LIB)/$(SONAME)
	ln -sf $(SONAME) $(INST_LIB)/libggi2d.so
	install -m 0644 include/ggi/ggi2d.h $(INST_INCLUDE)
	$(LDCONFIG)
endif

bindist::
	rm -rf $(BINNAME)
	ln -s . $(BINNAME)
	cp ../../doc/COPYING.LGPL COPYING
	strip `$(FINDDLLS)` $(SHLIB)
	tar -cvf $(TARBALL) $(BINNAME)/COPYING $(BINNAME)/.version \
		$(BINNAME)/libggi2d.conf \
		$(BINNAME)/templates/libggi2d.conf.templ $(BINNAME)/$(SHLIB) \
		`$(FINDDLLS)` $(BINNAME)/include/ggi/*.h \
		$(BINNAME)/man/*.* $(BINNAME)/patchlib \
		$(BINNAME)/scripts/doinstall $(BINNAME)/ggiinstall
	gzip $(TARBALL)
	rm -f $(BINNAME) COPYING
	cat bindist.head | sed -e "s|VERSION|$(VERSION)|g" > $(BINPACKAGE) 
	cat $(TARBALL).gz >> $(BINPACKAGE)
	chmod +x $(BINPACKAGE)

$(SHLIB)::
	rm -f $(SONAME) libggi2d.so
	ln -s $@ $(SONAME)
	ln -s $@ libggi2d.so

.PHONY:	demos

demos:
	$(MAKE) -C demos $(MFLAGS)

config:
ifeq ($(OS),IRIX)

# for now, create a standard config file for IRIX without KGI target,
# threads or configuration.  

	@echo "PREFIX=/usr/local" > .config
	@echo "CONFDIR=/etc/ggi" >> .config
	@echo "THREADS=no" >> .config
	@echo "IRIX configuration created. Now run make."

else

	./configure

endif
