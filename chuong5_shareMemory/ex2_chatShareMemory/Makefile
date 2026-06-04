CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -g
LDFLAGS = -lrt -lpthread

# Directories
SRC_DIR = src
BIN_DIR = bin
TEST_DIR = tests

# Source files
SERVER_SRC = $(SRC_DIR)/server.c $(SRC_DIR)/shm_utils.c
CLIENT_SRC = $(SRC_DIR)/client.c $(SRC_DIR)/shm_utils.c
TEST_SRC = $(TEST_DIR)/test_shm.c $(SRC_DIR)/shm_utils.c

# Output binaries
SERVER_BIN = $(BIN_DIR)/server
CLIENT_BIN = $(BIN_DIR)/client
TEST_BIN = $(BIN_DIR)/test_shm

# Default target
all: $(SERVER_BIN) $(CLIENT_BIN) $(TEST_BIN)

# Build server
$(SERVER_BIN): $(SERVER_SRC)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $@"

# Build client
$(CLIENT_BIN): $(CLIENT_SRC)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $@"

# Build test
$(TEST_BIN): $(TEST_SRC)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Built: $@"

# Build individual targets
server: $(SERVER_BIN)

client: $(CLIENT_BIN)

test: $(TEST_BIN)

# Run tests
run-test: $(TEST_BIN)
	$(TEST_BIN)

# Clean build artifacts
clean:
	rm -rf $(BIN_DIR)
	@echo "Cleaned build artifacts"

# Cleanup shared memory and semaphores (dangerous - use with caution)
cleanup-shm:
	rm -f /dev/shm/chat_shm
	@echo "Removed shared memory"

# Help
help:
	@echo "Available targets:"
	@echo "  make all         - Build all binaries (default)"
	@echo "  make server      - Build server binary only"
	@echo "  make client      - Build client binary only"
	@echo "  make test        - Build test binary only"
	@echo "  make run-test    - Build and run unit tests"
	@echo "  make clean       - Remove build artifacts"
	@echo "  make cleanup-shm - Remove shared memory (use with caution)"
	@echo "  make help        - Show this help message"

.PHONY: all server client test run-test clean cleanup-shm help
