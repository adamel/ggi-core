# $Id$

ifneq (.config,$(wildcard $(TOPLEVEL)/.config))
TOPLEVEL=$(shell pwd)/..
endif
include $(TOPLEVEL)/rules/defs

SHBINLDLIBS=-L.. $(GGILIBS)

INCS=-I../include -I/usr/local/include

SUBDIRS =
SHBINS = demo

ifeq ($(OS),SunOS)
demoSHBINLDLIBS=-lposix4
saverSHBINLDLIBS=-lposix4
else
ifeq ($(OS),IRIX)
demoSHBINLDLIBS=-lm
else
#SHBINS +=
endif
endif

SOURCES=$(SHBINS:%=%.c)

all::
	@echo Making demos ...

SUBDIRS-all::
	@echo Demo subdirs : $(SUBDIRS)

include $(TOPLEVEL)/Makerules
