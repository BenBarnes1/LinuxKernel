CC = gcc

CFLAGS = -Wall -Wextra -pthread

SRC = src/main.c src/file_writer.c

TARGET = bin/mutex_lab

TEST_TARGET = bin/test_counter

.PHONY: all run test clean

all: $(TARGET) $(TEST_TARGET)

$(TARGET):
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

$(TEST_TARGET):
	$(CC) $(CFLAGS) test/test_counter.c -o $(TEST_TARGET)

run:
	./$(TARGET)

test:
	./$(TEST_TARGET)

clean:
	rm -f bin/*
	rm -f shared_output.txt