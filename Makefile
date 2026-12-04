CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
TARGET = build/bayes_tree
SOURCES = src/main.c src/csv.c src/dictionary.c src/sample.c
HEADERS = src/csv.h src/dictionary.h src/sample.h

TEST_TARGETS = build/test_csv build/test_dictionary build/test_sample
TEST_SOURCES = src/csv.c src/dictionary.c src/sample.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

build/test_%: tests/test_%.c $(TEST_SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CC) $(CFLAGS) $< $(TEST_SOURCES) -o $@

test: $(TARGET) $(TEST_TARGETS)
	./build/test_csv
	./build/test_dictionary
	./build/test_sample
	./$(TARGET) tests/fixtures/small.csv tests/fixtures/small_states.csv

clean:
	rm -f $(TARGET) $(TEST_TARGETS)