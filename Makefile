CC = gcc

CFLAGS = -Wall -Wextra -std=c99 -Iinclude

LDFLAGS = -lm

SRC = $(wildcard src/*.c) \
      $(wildcard src/io/*.c) \
      $(wildcard src/transforms/*.c) \
      $(wildcard src/filters/*.c) \
      $(wildcard src/signal/*.c)

OUT = main

build:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

run: build
	./$(OUT)

clean:
	rm -f $(OUT)