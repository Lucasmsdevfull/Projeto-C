CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
SRC = $(wildcard src/*.c)
BIN = bin/jogo-damas

all: $(BIN)

$(BIN): $(SRC)
	@mkdir -p $(dir $@) obj
	$(CC) $(CFLAGS) $(SRC) -o $@

clean:
	rm -rf bin obj

.PHONY: all clean
