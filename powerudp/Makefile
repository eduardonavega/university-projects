CC = gcc
CFLAGS = -Wall -Wextra -Wno-unused-parameter -O2 -pthread
PROGRAMS = cliente servidor multicast_servidor multicast_cliente cliente1 cliente2

.PHONY: all clean

all: $(PROGRAMS)

cliente: cliente.c
	$(CC) $(CFLAGS) -o $@ $<

servidor: servidor.c powerudp.h
	$(CC) $(CFLAGS) -o $@ $<

multicast_servidor: multicast_servidor.c powerudp.h
	$(CC) $(CFLAGS) -o $@ $<

multicast_cliente: multicast_cliente.c powerudp.c powerudp.h
	$(CC) $(CFLAGS) -o $@ multicast_cliente.c powerudp.c

cliente1: main_cliente1.c powerudp.c powerudp.h
	$(CC) $(CFLAGS) -o $@ main_cliente1.c powerudp.c

cliente2: main_cliente2.c powerudp.c powerudp.h
	$(CC) $(CFLAGS) -o $@ main_cliente2.c powerudp.c

clean:
	rm -f $(PROGRAMS)
