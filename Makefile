CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
TARGET = build/bayes_tree
SOURCES = src/main.c src/csv.c src/dictionary.c src/sample.c
HEADERS = src/csv.h src/dictionary.h src/sample.h

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

test: $(TARGET)
	./$(TARGET) tests/fixtures/small.csv tests/fixtures/small_states.csv

clean:
	rm -f $(TARGET)