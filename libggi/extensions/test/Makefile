CFLAGS=-O2 -Wall -I../../include -I/usr/local/include -L../..

exttest1: exttest1.o test1.o test2.o
	$(CC) $(CFLAGS) $^ -lggi -o $@

clean:
	rm -f *.o

install:

