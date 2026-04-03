CC = gcc
CFLAGS = -Wall -std=c11

all: server3 server3udp6 server3tcp server3tcp6 \
     client3 client3udp6 client3tcp client3tcp6 clientraw

libpalindrome.o: libpalindrome.c libpalindrome.h
	$(CC) $(CFLAGS) -c libpalindrome.c

server3: server3.c libpalindrome.o
	$(CC) $(CFLAGS) server3.c libpalindrome.o -o server3

server3udp6: server3udp6.c libpalindrome.o
	$(CC) $(CFLAGS) server3udp6.c libpalindrome.o -o server3udp6

server3tcp: server3tcp.c libpalindrome.o
	$(CC) $(CFLAGS) server3tcp.c libpalindrome.o -o server3tcp

server3tcp6: server3tcp6.c libpalindrome.o
	$(CC) $(CFLAGS) server3tcp6.c libpalindrome.o -o server3tcp6

client3: client3.c
	$(CC) $(CFLAGS) client3.c -o client3

client3udp6: client3udp6.c
	$(CC) $(CFLAGS) client3udp6.c -o client3udp6

client3tcp: client3tcp.c
	$(CC) $(CFLAGS) client3tcp.c -o client3tcp

client3tcp6: client3tcp6.c
	$(CC) $(CFLAGS) client3tcp6.c -o client3tcp6

clientraw: clientraw.c
	$(CC) $(CFLAGS) clientraw.c -o clientraw

clean:
	rm -f *.o server3 server3udp6 server3tcp server3tcp6 \
          client3 client3udp6 client3tcp client3tcp6 clientraw
