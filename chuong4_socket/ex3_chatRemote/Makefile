CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
LDFLAGS = -lm

# Directories
SRC_DIR = src
BIN_DIR = bin
TEST_DIR = tests

# Source files
SRC_FILES = $(SRC_DIR)/file_utils.c
SENDER_SRC = $(SRC_DIR)/sender.c $(SRC_FILES)
RECEIVER_SRC = $(SRC_DIR)/receiver.c $(SRC_FILES)
TEST_SRC = $(TEST_DIR)/test_file.c $(SRC_FILES)

# Output executables
SENDER = $(BIN_DIR)/sender
RECEIVER = $(BIN_DIR)/receiver
TEST = $(BIN_DIR)/test_file

# Phony targets
.PHONY: all clean test build sender receiver help

# Default target
all: build

# Build all executables
build: $(SENDER) $(RECEIVER)
	@echo "Build complete: $(SENDER) $(RECEIVER)"

# Sender executable
$(SENDER): $(SENDER_SRC)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $@"

# Receiver executable
$(RECEIVER): $(RECEIVER_SRC)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $@"

# Test executable
$(TEST): $(TEST_SRC)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $@"

# Run unit tests
test: $(TEST)
	@echo "Running unit tests..."
	@./$(TEST)

# Run receiver (server mode)
receiver: $(RECEIVER)
	@echo "Starting receiver server on port 9999..."
	@echo "Usage: make receiver PORT=<port>"
	@./$(RECEIVER) ${PORT:-9999}

# Run sender (client mode)
sender: $(SENDER)
	@echo "Please specify file to send"
	@echo "Usage: make sender FILE=<filepath> HOST=<receiver_ip> PORT=<port>"

# Clean build artifacts
clean:
	@rm -rf $(BIN_DIR)
	@rm -f $(SRC_DIR)/*.o $(TEST_DIR)/*.o
	@rm -f received_files/*
	@echo "Cleaned build artifacts"

# Help
help:
	@echo "TCP File Transfer - Makefile Commands"
	@echo "======================================"
	@echo ""
	@echo "Build commands:"
	@echo "  make           - Build both sender and receiver"
	@echo "  make build     - Same as 'make'"
	@echo "  make sender    - Build sender executable"
	@echo "  make receiver  - Build receiver executable"
	@echo "  make test      - Build and run unit tests"
	@echo ""
	@echo "Run commands:"
	@echo "  make receiver PORT=9999 - Run receiver server"
	@echo ""
	@echo "Cleaning:"
	@echo "  make clean     - Remove all build artifacts"
	@echo ""
	@echo "Usage example:"
	@echo "  Terminal 1: make receiver"
	@echo "  Terminal 2: ./bin/sender /path/to/file.bin 127.0.0.1 9999"
	@echo ""

.DEFAULT_GOAL := all
