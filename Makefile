CC = gcc
CFLAGS = -Wall -Wextra

minichat: main.c message.c liste.c historique.c message.h liste.h historique.h
	$(CC) $(CFLAGS) main.c message.c liste.c historique.c -o minichat

run: minichat
	.\minichat.exe

test: tests.c message.c liste.c message.h liste.h
	$(CC) $(CFLAGS) tests.c message.c liste.c -o tests
	.\tests.exe

clean:
	del minichat.exe tests.exe
