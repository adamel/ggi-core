ifneq (.config,$(wildcard $(LIBGGI_TOPLEVEL)/.config))
LIBGGI_TOPLEVEL=$(shell pwd)/../..
CONFLEVEL=$(LIBGGI_TOPLEVEL)/../../config
endif

SHBINLDLIBS=-L$(LIBGGI_TOPLEVEL) $(GGILIBS)

exttest1:: exttest1.o test1.o test2.o
	$(SHBINLINKER) -o $@ $^  $(_SHBINLDFLAGS) $(SHBINCFLAGS) -o $@ $(SHBINOBJECTS)

clean::
	rm -f *.o exttest1
include $(LIBGGI_TOPLEVEL)/Makerules

