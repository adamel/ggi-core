# $Id$

ifneq (.config,$(wildcard $(LIBGGI_TOPLEVEL)/.config))
LIBGGI_TOPLEVEL=$(shell pwd)/..
CONFLEVEL=$(LIBGGI_TOPLEVEL)/../../config
endif
include $(CONFLEVEL)/rules/defs

SHBINLDLIBS=-L.. $(GGILIBS)

saverSHBINLDLIBS=-lm
dotsSHBINLDLIBS=-lm

INCS=-I../include -I/usr/local/include

SUBDIRS = titler vr
SHBINS = demo saver showaccel mandel speed dots testpattern texttest \
stars subdemo checkmode te_demo flying_ggis rds # showaccel2

ifeq ($(OS),OSF1)
starsSHBINLDLIBS=-lm
flying_ggisSHBINLDLIBS=-lm
else
ifeq ($(OS),SunOS)
demoSHBINLDLIBS=-lposix4
saverSHBINLDLIBS=-lposix4
else
ifeq ($(OS),IRIX)
demoSHBINLDLIBS=-lm
else
SHBINS += tunemode sndshow
endif
endif
endif

SOURCES=$(SHBINS:%=%.c)

all::
	@echo Making demos ...

SUBDIRS-all::
	@echo Demo subdirs : $(SUBDIRS)

include $(LIBGGI_TOPLEVEL)/Makerules
