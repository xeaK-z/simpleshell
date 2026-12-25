CC      = gcc
CFLAGS  = -Wall -Wextra -g -std=c11 -D_DEFAULT_SOURCE

SRC     = src/simpleshell.c src/utility.c
HDR     = src/simpleshell.h
BIN     = bin/simpleshell

.PHONY: all clean

all: $(BIN)

$(BIN): $(SRC) $(HDR)
	mkdir -p bin
	$(CC) $(CFLAGS) $(SRC) -o $@

clean:
	rm -f $(BIN)
