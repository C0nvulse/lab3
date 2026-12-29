CC = gcc
CFLAGS = -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8

lab3.exe: main.o queue.o sort.o io.o bench.o
	$(CC) main.o queue.o sort.o io.o bench.o -o lab3.exe

main.o: main.c io.h queue.h bench.h
	$(CC) $(CFLAGS) -c main.c

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c queue.c

sort.o: sort.c sort.h queue.h
	$(CC) $(CFLAGS) -c sort.c

io.o: io.c io.h sort.h queue.h
	$(CC) $(CFLAGS) -c io.c

bench.o: bench.c bench.h io.h sort.h queue.h
	$(CC) $(CFLAGS) -c bench.c
