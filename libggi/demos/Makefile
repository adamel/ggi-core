# $Id$

ifneq (.config,$(wildcard $(TOPLEVEL)/.config))
TOPLEVEL=$(shell pwd)/..
CONFLEVEL=$(TOPLEVEL)/../../config
endif
include $(CONFLEVEL)/rules/defs

SHBINLDLIBS=-L.. $(GGILIBS)

saverSHBINLDLIBS=-lm
dotsSHBINLDLIBS=-lm

INCS=-I../include -I/usr/local/include

SUBDIRS = titler vr
SHBINS = demo saver showaccel mandel speed dots testpattern texttest \
stars subdemo checkmode te_demo flying_ggis #showaccel2

ifeq ($(OS),OSF1)
starsSHBINLDLIBS=-lm
flying_ggisSHBINLDLIBS=-lm
endif
ifeq ($(OS),SunOS)
demoSHBINLDLIBS=-lposix4
saverSHBINLDLIBS=-lposix4
else
ifeq ($(OS),IRIX)
demoSHBINLDLIBS=-lm
else
SHBINS += tunemode rds sndshow
endif
endif

SOURCES=$(SHBINS:%=%.c)

all::
	@echo Making demos ...

SUBDIRS-all::
	@echo Demo subdirs : $(SUBDIRS)

include $(TOPLEVEL)/Makerules
