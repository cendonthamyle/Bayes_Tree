CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
ENTRADA ?= entrada.txt
BIN = ../build/kruskal_example

.PHONY: all
all: $(BIN)
	$(BIN) "$(ENTRADA)" > dados.js.tmp && mv dados.js.tmp dados.js

$(BIN): main.c kruskal.c kruskal.h Makefile
	mkdir -p ../build
	$(CC) $(CFLAGS) main.c kruskal.c -o $@
