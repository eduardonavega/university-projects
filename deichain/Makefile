CC = gcc
CFLAGS = -Wall -Wextra -pthread -I. -g -O2
LDLIBS = -lcrypto
PROGRAMS = Controller Validator Statistics TxGen

.PHONY: all clean

all: $(PROGRAMS)

Controller: Controller.o Miner.o pow.o log.o ipc.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

Validator: Validator.o pow.o log.o ipc.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

Statistics: Statistics.o pow.o log.o ipc.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

TxGen: TxGen.o log.o ipc.o
	$(CC) $(CFLAGS) -o $@ $^ $(LDLIBS)

%.o: %.c deichain.h funcoes.h pow.h ipc.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(PROGRAMS) *.o
