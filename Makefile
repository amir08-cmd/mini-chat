CC = gcc
CFLAGS = -Wall -Wextra

minichat: main.c message.c liste.c historique.c log.c message.h liste.h historique.h log.h
	$(CC) $(CFLAGS) main.c message.c liste.c historique.c log.c -o minichat

run: minichat
	./minichat

test: tests.c message.c liste.c message.h liste.h
	$(CC) $(CFLAGS) tests.c message.c liste.c -o tests
	./tests

clean:
	rm -f minichat tests
