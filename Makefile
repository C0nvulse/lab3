CC = gcc
CFLAGS = -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8
OBJ = main.o queue.o sort.o io.o bench.o

.PHONY: all clean bench graphs

all: lab3.exe

lab3.exe: $(OBJ)
	$(CC) $(OBJ) -o lab3.exe -lm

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

bench: lab3.exe
	./lab3.exe --bench

graphs: bench
	python graphs.py

clean:
	powershell -NoProfile -Command "Remove-Item -LiteralPath 'main.o','queue.o','sort.o','io.o','bench.o','lab3.exe' -ErrorAction SilentlyContinue"
