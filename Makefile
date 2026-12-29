.PHONY: all clean bench

all: lab3.exe

lab3.exe: main.o queue.o sort.o io.o bench.o
	gcc main.o queue.o sort.o io.o bench.o -o lab3.exe

main.o: main.c io.h queue.h bench.h
	gcc -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 -c main.c

queue.o: queue.c queue.h
	gcc -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 -c queue.c

sort.o: sort.c sort.h queue.h
	gcc -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 -c sort.c

io.o: io.c io.h sort.h queue.h
	gcc -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 -c io.c

bench.o: bench.c bench.h io.h sort.h queue.h
	gcc -std=c17 -O2 -Wall -Wextra -finput-charset=UTF-8 -fexec-charset=UTF-8 -c bench.c

bench: lab3.exe
	./lab3.exe --bench

clean:
	powershell -NoProfile -Command "Remove-Item -LiteralPath 'main.o','queue.o','sort.o','io.o','bench.o','lab3.exe' -ErrorAction SilentlyContinue"
