CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
LDLIBS = -lm
TARGET = build/bayes_tree

SOURCES = src/main.c src/csv.c src/dictionary.c src/sample.c \
          src/mutual_info.c src/chow_liu.c src/network_export.c

HEADERS = src/csv.h src/dictionary.h src/sample.h \
          src/mutual_info.h src/chow_liu.h src/network_export.h

TEST_TARGETS = build/test_csv build/test_dictionary build/test_sample \
               build/test_mutual_info build/test_chow_liu

TEST_SOURCES = src/csv.c src/dictionary.c src/sample.c \
               src/mutual_info.c src/chow_liu.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CC) $(CFLAGS) $(SOURCES) $(LDLIBS) -o $(TARGET)

build/test_%: tests/test_%.c $(TEST_SOURCES) $(HEADERS) Makefile
	mkdir -p build
	$(CC) $(CFLAGS) $< $(TEST_SOURCES) $(LDLIBS) -o $@

test: $(TARGET) $(TEST_TARGETS)
	./build/test_csv
	./build/test_dictionary
	./build/test_sample
	./build/test_mutual_info
	./build/test_chow_liu
	./$(TARGET) tests/fixtures/small.csv tests/fixtures/small_states.csv

clean:
	rm -f $(TARGET) $(TEST_TARGETS)