CFLAGS=-O2 -Wall -I$(LIBGGI_TOPLEVEL)/include -I$(LIBGGI_TOPLEVEL)/../../include -L$(LIBGGI_TOPLEVEL)

exttest1: exttest1.o test1.o test2.o
	$(CC) $(CFLAGS) $^ -lggi -o $@

clean:
	rm -f *.o exttest1

install:

