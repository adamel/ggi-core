# $Id$

ifneq (.config,$(wildcard $(LIBGGI_TOPLEVEL)/.config))
LIBGGI_TOPLEVEL=$(shell pwd)/..
CONFLEVEL=$(LIBGGI_TOPLEVEL)/../../config
endif
include $(CONFLEVEL)/rules/defs

SHBINLDLIBS=-L.. $(GGILIBS)

saverSHBINLDLIBS=-lm
dotsSHBINLDLIBS=-lm

INCS=-I../include

SUBDIRS = titler vr
SHBINS = findleaks demo saver showaccel mandel dots testpattern texttest \
stars subdemo checkmode te_demo flying_ggis rds pageflip
# Disabled for now
#SHBINS += speed

ifeq ($(OS),OSF1)
starsSHBINLDLIBS=-lm
flying_ggisSHBINLDLIBS=-lm
endif

ifeq ($(OS),SunOS)
demoSHBINLDLIBS=-lposix4
saverSHBINLDLIBS=-lposix4
endif

ifeq ($(OS),IRIX)
demoSHBINLDLIBS=-lm
endif

ifeq ($(OS),Linux)
SHBINS += sndshow
endif

ifeq ($(TARG_kgi),on)
SHBINS += tunemode 
endif

SOURCES=$(SHBINS:%=%.c)

all::
	@echo Making demos ...

SUBDIRS-all::
	@echo Demo subdirs : $(SUBDIRS)

include $(LIBGGI_TOPLEVEL)/Makerules
