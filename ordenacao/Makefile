CC = gcc
CFLAGS = -Wall -Wextra -O2

SRC = src/main.c src/mergesort.c src/quicksort.c
OUT = ordenar.exe

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

test: all
	bash tests/test.sh

clean:
	del /Q $(OUT)