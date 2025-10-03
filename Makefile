CC=gcc
CFLAGS=-O2 -Wall -Wextra -pthread

OBJS=main.o server.o threadpool.o http.o router.o ratelimit.o

all: server

server: $(OBJS)
	$(CC) $(CFLAGS) -o server $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o server
