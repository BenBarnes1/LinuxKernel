CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -pthread
LDFLAGS = -lpthread

SRC_DIR = src
TEST_DIR = tests
BIN_DIR = bin
DOCS_DIR = docs

# Main program
MAIN_TARGET = $(BIN_DIR)/main
MAIN_SRC = $(SRC_DIR)/main.c $(SRC_DIR)/sync_utils.c
MAIN_OBJ = $(MAIN_SRC:.c=.o)

# Test program
TEST_TARGET = $(BIN_DIR)/test_concurrency
TEST_SRC = $(TEST_DIR)/test_concurrency.c
TEST_OBJ = $(TEST_SRC:.c=.o)

# Output files
OUTPUT1 = $(BIN_DIR)/output1.txt
OUTPUT2 = $(BIN_DIR)/output2.txt

.PHONY: all clean test build help

all: $(MAIN_TARGET)

build: clean all

$(MAIN_TARGET): $(MAIN_OBJ) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "✅ Biên dịch thành công: $@"

$(TEST_TARGET): $(TEST_OBJ) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "✅ Biên dịch Test thành công: $@"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

run: $(MAIN_TARGET)
	@echo "▶️  Chạy chương trình..."
	@rm -f $(OUTPUT1) $(OUTPUT2)
	@./$(MAIN_TARGET)
	@echo ""
	@echo "📄 Nội dung output1.txt:"
	@cat $(OUTPUT1)
	@echo ""
	@echo "📄 Nội dung output2.txt:"
	@cat $(OUTPUT2)

test: $(TEST_TARGET) run
	@echo ""
	@echo "▶️  Chạy Unit Test..."
	@./$(TEST_TARGET)

clean:
	@rm -f $(SRC_DIR)/*.o $(TEST_DIR)/*.o
	@rm -f $(BIN_DIR)/*
	@echo "✅ Dọn dẹp hoàn tất"

help:
	@echo "=== Makefile Commands ==="
	@echo "  make              - Biên dịch chương trình"
	@echo "  make build        - Clean và biên dịch lại"
	@echo "  make run          - Chạy chương trình"
	@echo "  make test         - Chạy unit test"
	@echo "  make clean        - Xóa file object và binary"
	@echo "  make help         - In trợ giúp này"
