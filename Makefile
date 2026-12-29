CC = gcc
CFLAGS = -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8

lab3.exe: main.o lab.o bench.o
	$(CC) main.o lab.o bench.o -o lab3.exe

main.o: main.c lab.h
	$(CC) $(CFLAGS) -c main.c

lab.o: lab.c lab.h
	$(CC) $(CFLAGS) -c lab.c

bench.o: bench.c lab.h
	$(CC) $(CFLAGS) -c bench.c
