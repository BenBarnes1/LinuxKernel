# Makefile for TCP Chat Application
# Compiler and flags
CC := gcc
CFLAGS := -Wall -Wextra -std=c99 -g
LDFLAGS := -lpthread

# Directories
SRC_DIR := src
TEST_DIR := tests
BIN_DIR := bin
DOCS_DIR := docs

# Source files
CHAT_UTILS := $(SRC_DIR)/chat_utils.c
SERVER_SRC := $(SRC_DIR)/server.c
CLIENT_SRC := $(SRC_DIR)/client.c
TEST_SRC := $(TEST_DIR)/test_chat.c

# Object files
CHAT_UTILS_OBJ := $(BIN_DIR)/chat_utils.o
SERVER_OBJ := $(BIN_DIR)/server.o
CLIENT_OBJ := $(BIN_DIR)/client.o
TEST_OBJ := $(BIN_DIR)/test_chat.o

# Executables
SERVER_BIN := $(BIN_DIR)/server
CLIENT_BIN := $(BIN_DIR)/client
TEST_BIN := $(BIN_DIR)/test_chat

# Default target
.PHONY: all
all: $(BIN_DIR) $(SERVER_BIN) $(CLIENT_BIN) $(TEST_BIN)

# Create bin directory if it doesn't exist
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)
	@echo "Created directory $(BIN_DIR)"

# Compile chat_utils object file
$(CHAT_UTILS_OBJ): $(CHAT_UTILS) $(SRC_DIR)/chat_utils.h
	$(CC) $(CFLAGS) -c $(CHAT_UTILS) -o $(CHAT_UTILS_OBJ)
	@echo "Compiled chat_utils.o"

# Compile server object file
$(SERVER_OBJ): $(SERVER_SRC) $(SRC_DIR)/chat_utils.h
	$(CC) $(CFLAGS) -c $(SERVER_SRC) -o $(SERVER_OBJ)
	@echo "Compiled server.o"

# Compile client object file
$(CLIENT_OBJ): $(CLIENT_SRC) $(SRC_DIR)/chat_utils.h
	$(CC) $(CFLAGS) -c $(CLIENT_SRC) -o $(CLIENT_OBJ)
	@echo "Compiled client.o"

# Compile test object file
$(TEST_OBJ): $(TEST_SRC) $(SRC_DIR)/chat_utils.h
	$(CC) $(CFLAGS) -c $(TEST_SRC) -o $(TEST_OBJ)
	@echo "Compiled test_chat.o"

# Link server executable
$(SERVER_BIN): $(CHAT_UTILS_OBJ) $(SERVER_OBJ)
	$(CC) $(CFLAGS) -o $(SERVER_BIN) $(CHAT_UTILS_OBJ) $(SERVER_OBJ) $(LDFLAGS)
	@echo "Linked $(SERVER_BIN)"

# Link client executable
$(CLIENT_BIN): $(CHAT_UTILS_OBJ) $(CLIENT_OBJ)
	$(CC) $(CFLAGS) -o $(CLIENT_BIN) $(CHAT_UTILS_OBJ) $(CLIENT_OBJ) $(LDFLAGS)
	@echo "Linked $(CLIENT_BIN)"

# Link test executable
$(TEST_BIN): $(CHAT_UTILS_OBJ) $(TEST_OBJ)
	$(CC) $(CFLAGS) -o $(TEST_BIN) $(CHAT_UTILS_OBJ) $(TEST_OBJ) $(LDFLAGS)
	@echo "Linked $(TEST_BIN)"

# Test target - run unit tests
.PHONY: test
test: $(TEST_BIN)
	@echo "\n=== Running Unit Tests ==="
	@$(TEST_BIN)

# Check target - run valgrind checks
.PHONY: check
check: $(TEST_BIN)
	@echo "\n=== Running Memory Check with Valgrind (Memcheck) ==="
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
		--verbose $(TEST_BIN)
	@echo "\n=== Running Thread Checks with Valgrind (Helgrind) ==="
	valgrind --tool=helgrind --verbose $(TEST_BIN)

# Memory check only
.PHONY: memcheck
memcheck: $(TEST_BIN)
	@echo "\n=== Running Memory Check with Valgrind ==="
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes \
		--verbose $(TEST_BIN)

# Thread check only
.PHONY: helgrind
helgrind: $(TEST_BIN)
	@echo "\n=== Running Thread Checks with Valgrind (Helgrind) ==="
	valgrind --tool=helgrind --verbose $(TEST_BIN)

# Server target - run server
.PHONY: server
server: $(SERVER_BIN)
	@echo "Starting server on 127.0.0.1:8080"
	@$(SERVER_BIN)

# Client target - run client
.PHONY: client
client: $(CLIENT_BIN)
	@echo "Connecting to server on 127.0.0.1:8080"
	@$(CLIENT_BIN)

# Clean target
.PHONY: clean
clean:
	@rm -rf $(BIN_DIR)
	@echo "Cleaned bin/ directory"

# Rebuild target
.PHONY: rebuild
rebuild: clean all
	@echo "Rebuild complete"

# Help target
.PHONY: help
help:
	@echo "Available targets:"
	@echo "  all       - Build all executables (default)"
	@echo "  test      - Run unit tests"
	@echo "  check     - Run valgrind checks (memcheck + helgrind)"
	@echo "  memcheck  - Run valgrind memory checks only"
	@echo "  helgrind  - Run valgrind thread checks only"
	@echo "  server    - Build and run server"
	@echo "  client    - Build and run client"
	@echo "  clean     - Remove bin/ directory"
	@echo "  rebuild   - Clean and build all"
	@echo "  help      - Show this help message"

# Print variables for debugging
.PHONY: info
info:
	@echo "Project Configuration:"
	@echo "  CC: $(CC)"
	@echo "  CFLAGS: $(CFLAGS)"
	@echo "  LDFLAGS: $(LDFLAGS)"
	@echo "  BIN_DIR: $(BIN_DIR)"
	@echo "  SRC_DIR: $(SRC_DIR)"
	@echo "  TEST_DIR: $(TEST_DIR)"
