CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
TARGET = build/bayes_tree

.PHONY: all test clean

all: $(TARGET)

$(TARGET): src/main.c Makefile
	mkdir -p build
	$(CC) $(CFLAGS) src/main.c -o $(TARGET)

test: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)