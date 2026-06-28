CC = gcc

CFLAGS = -Wall -Wextra -std=c99 -Iinclude -g 

LDFLAGS = -lm -lhdf5_serial

SRC = $(wildcard src/*.c) \
      $(wildcard src/io/*.c) \
      $(wildcard src/transforms/*.c) \
      $(wildcard src/filters/*.c) \
      $(wildcard src/signal/*.c) \
      $(wildcard src/utils/*.c)

OUT = main

build:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT) $(LDFLAGS)

run: build
	./$(OUT)

clean:
	rm -f $(OUT)
