CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O3 -pthread
LDFLAGS = -lpthread -lm

# Directories
SRC_DIR = src
TEST_DIR = tests
BIN_DIR = bin
OBJ_DIR = build

# Source files
SRCS = $(SRC_DIR)/main.c $(SRC_DIR)/matrix_utils.c $(SRC_DIR)/thread_mul.c
OBJS = $(OBJ_DIR)/main.o $(OBJ_DIR)/matrix_utils.o $(OBJ_DIR)/thread_mul.o

TEST_SRCS = $(TEST_DIR)/test_matrix.c
TEST_OBJS = $(OBJ_DIR)/test_matrix.o $(OBJ_DIR)/matrix_utils.o $(OBJ_DIR)/thread_mul.o

# Targets
TARGET = $(BIN_DIR)/matrix_multiply
TEST_TARGET = $(BIN_DIR)/test_matrix

# Default target
all: $(TARGET)

# Create directories
$(OBJ_DIR) $(BIN_DIR):
	mkdir -p $@

# Main executable
$(TARGET): $(OBJ_DIR) $(BIN_DIR) $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)
	@echo "Build complete: $(TARGET)"

# Test executable
test: $(OBJ_DIR) $(BIN_DIR) $(TEST_OBJS)
	$(CC) $(TEST_OBJS) -o $(TEST_TARGET) $(LDFLAGS)
	@echo "Test build complete: $(TEST_TARGET)"
	./$(TEST_TARGET)

# Object files compilation
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c $(SRC_DIR)/matrix_utils.h $(SRC_DIR)/thread_mul.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(OBJ_DIR)/main.o

$(OBJ_DIR)/matrix_utils.o: $(SRC_DIR)/matrix_utils.c $(SRC_DIR)/matrix_utils.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/matrix_utils.c -o $(OBJ_DIR)/matrix_utils.o

$(OBJ_DIR)/thread_mul.o: $(SRC_DIR)/thread_mul.c $(SRC_DIR)/thread_mul.h $(SRC_DIR)/matrix_utils.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(SRC_DIR)/thread_mul.c -o $(OBJ_DIR)/thread_mul.o

$(OBJ_DIR)/test_matrix.o: $(TEST_DIR)/test_matrix.c $(SRC_DIR)/matrix_utils.h $(SRC_DIR)/thread_mul.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $(TEST_DIR)/test_matrix.c -o $(OBJ_DIR)/test_matrix.o

# Run the main program
run: $(TARGET)
	./$(TARGET)

# Run with memory check using valgrind
valgrind: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

# Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Clean complete"

# Phony targets
.PHONY: all test run valgrind clean
