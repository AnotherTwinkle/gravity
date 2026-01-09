CC = gcc
CFLAGS = -Wall  -O2
SDL = `pkg-config sdl3 --cflags --libs`

all: main

main: main.c
	$(CC) main.c -o main $(CFLAGS) $(SDL)

run : all
	./main

clean:
	rm -f main
	rm -f *.o