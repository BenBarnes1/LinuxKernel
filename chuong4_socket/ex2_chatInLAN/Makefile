CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -D_POSIX_C_SOURCE=200809L -pthread
LDFLAGS = -lpthread

# Directories
SRC_DIR = src
TEST_DIR = tests
BIN_DIR = bin

# Source files
CHAT_UTILS = $(SRC_DIR)/chat_utils.c
SERVER_SRC = $(SRC_DIR)/server.c
CLIENT_SRC = $(SRC_DIR)/client.c
TEST_SRC = $(TEST_DIR)/test_chat.c

# Object files
CHAT_UTILS_OBJ = $(BIN_DIR)/chat_utils.o
SERVER_OBJ = $(BIN_DIR)/server.o
CLIENT_OBJ = $(BIN_DIR)/client.o
TEST_OBJ = $(BIN_DIR)/test_chat.o

# Executable files
SERVER_BIN = $(BIN_DIR)/server
CLIENT_BIN = $(BIN_DIR)/client
TEST_BIN = $(BIN_DIR)/test_chat

# Default target
.PHONY: all
all: $(SERVER_BIN) $(CLIENT_BIN) $(TEST_BIN)

# Build object files
$(BIN_DIR)/%.o: $(SRC_DIR)/%.c $(SRC_DIR)/chat_utils.h
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/test_chat.o: $(TEST_DIR)/test_chat.c $(SRC_DIR)/chat_utils.h
	$(CC) $(CFLAGS) -c $< -o $@

# Build server
$(SERVER_BIN): $(SERVER_OBJ) $(CHAT_UTILS_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "[BUILD] Server executable created: $@"

# Build client
$(CLIENT_BIN): $(CLIENT_OBJ) $(CHAT_UTILS_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "[BUILD] Client executable created: $@"

# Build test
$(TEST_BIN): $(TEST_OBJ) $(CHAT_UTILS_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "[BUILD] Test executable created: $@"

# Run tests
.PHONY: test
test: $(TEST_BIN)
	@echo "=== Running Unit Tests ==="
	./$(TEST_BIN)

# Valgrind memory check for server
.PHONY: check-server
check-server: $(SERVER_BIN)
	@echo "=== Memory Check: Server (timeout in 5 seconds) ==="
	timeout 5 valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose $(SERVER_BIN) 2>&1 | head -100 || true

# Valgrind memory check for client (with dummy IP)
.PHONY: check-client
check-client: $(CLIENT_BIN)
	@echo "=== Memory Check: Client (timeout in 2 seconds) ==="
	timeout 2 valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose $(CLIENT_BIN) 192.168.1.1 2>&1 | head -100 || true

# Valgrind memory check for tests
.PHONY: check-test
check-test: $(TEST_BIN)
	@echo "=== Memory Check: Unit Tests ==="
	valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose $(TEST_BIN)

# Full memory check
.PHONY: check
check: check-test
	@echo "=== Memory check (test) completed ==="

# Clean up
.PHONY: clean
clean:
	@rm -f $(BIN_DIR)/*.o $(BIN_DIR)/server $(BIN_DIR)/client $(BIN_DIR)/test_chat
	@echo "[CLEAN] Build artifacts removed"

# Display usage
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  make all          - Build all executables (server, client, test)"
	@echo "  make test         - Run unit tests"
	@echo "  make check        - Run Valgrind memory check"
	@echo "  make check-server - Run Valgrind on server"
	@echo "  make check-client - Run Valgrind on client"
	@echo "  make check-test   - Run Valgrind on tests"
	@echo "  make clean        - Remove build artifacts"
	@echo "  make help         - Show this help message"
	@echo ""
	@echo "Usage:"
	@echo "  Terminal 1: ./bin/server"
	@echo "  Terminal 2: ./bin/client <server_ip>"
	@echo "  Example:    ./bin/client 192.168.1.100"
