CC = gcc
CFLAGS = -Wall -Wextra -I../include
LDFLAGS =

BIN = run_tests
SRC = main.c

all: test

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $(BIN) $(SRC) ../src/cartridge.c

test: $(BIN)
	./$(BIN)

.PHONY: all test
