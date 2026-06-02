# =============================================================================
# Makefile: Build các bài toán Multithreading
# =============================================================================
# Cách sử dụng:
#   make              - Build tất cả
#   make single       - Build single-thread version
#   make multi        - Build multi-thread version
#   make test         - Build unit test
#   make run_single   - Chạy single-thread version
#   make run_multi    - Chạy multi-thread version
#   make run_test     - Chạy unit test
#   make run_all      - Chạy tất cả
#   make clean        - Xóa các file build
#   make valgrind     - Chạy với Valgrind kiểm tra rò rỉ bộ nhớ
# =============================================================================

# Biến
CC = gcc
CFLAGS = -Wall -Wextra -O2 -g -std=c99
PTHREAD_FLAG = -lpthread
BIN_DIR = ./bin
SRC_DIR = ./src
TEST_DIR = ./tests
VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes

# Tên file đầu ra
SINGLE_TARGET = $(BIN_DIR)/single_thread
MULTI_TARGET = $(BIN_DIR)/multi_thread
TEST_TARGET = $(BIN_DIR)/test

# Mục tiêu mặc định
.PHONY: all single multi test clean run_single run_multi run_test run_all valgrind_single valgrind_multi valgrind_test

all: single multi test
	@echo "✓ Build hoàn tất!"

# Build single-thread version
single: $(SINGLE_TARGET)

$(SINGLE_TARGET): $(SRC_DIR)/single_thread.c
	@echo "Building: Single-thread version..."
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "✓ Tạo file: $@"

# Build multi-thread version
multi: $(MULTI_TARGET)

$(MULTI_TARGET): $(SRC_DIR)/multi_thread.c
	@echo "Building: Multi-thread version..."
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(PTHREAD_FLAG) -o $@ $^
	@echo "✓ Tạo file: $@"

# Build unit test
test: $(TEST_TARGET)

$(TEST_TARGET): $(TEST_DIR)/test.c
	@echo "Building: Unit test..."
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^
	@echo "✓ Tạo file: $@"

# Chạy single-thread version
run_single: single
	@echo "\n========== Chạy Single-thread Version =========="
	@$(SINGLE_TARGET)

# Chạy multi-thread version
run_multi: multi
	@echo "\n========== Chạy Multi-thread Version =========="
	@$(MULTI_TARGET)

# Chạy unit test
run_test: test
	@echo "\n========== Chạy Unit Test =========="
	@$(TEST_TARGET)

# Chạy tất cả
run_all: run_test run_single run_multi
	@echo "\n========== So sánh kết quả =========="
	@echo "Kiểm tra: Cả hai version phải cho kết quả 50,000,000,000"

# Kiểm tra rò rỉ bộ nhớ với Valgrind - Single-thread
valgrind_single: single
	@echo "\n========== Valgrind: Single-thread Version =========="
	$(VALGRIND) $(SINGLE_TARGET)

# Kiểm tra rò rỉ bộ nhớ với Valgrind - Multi-thread
valgrind_multi: multi
	@echo "\n========== Valgrind: Multi-thread Version =========="
	$(VALGRIND) $(MULTI_TARGET)

# Kiểm tra rò rỉ bộ nhớ với Valgrind - Unit Test
valgrind_test: test
	@echo "\n========== Valgrind: Unit Test =========="
	$(VALGRIND) $(TEST_TARGET)

# Xóa các file build
clean:
	@echo "Xóa các file build..."
	@rm -rf $(BIN_DIR)
	@echo "✓ Xóa hoàn tát"

# Giúp đỡ
help:
	@echo "Makefile commands:"
	@echo "  make              - Build tất cả"
	@echo "  make single       - Build single-thread version"
	@echo "  make multi        - Build multi-thread version"
	@echo "  make test         - Build unit test"
	@echo "  make run_single   - Chạy single-thread version"
	@echo "  make run_multi    - Chạy multi-thread version"
	@echo "  make run_test     - Chạy unit test"
	@echo "  make run_all      - Chạy tất cả"
	@echo "  make valgrind_single   - Kiểm tra bộ nhớ (single-thread)"
	@echo "  make valgrind_multi    - Kiểm tra bộ nhớ (multi-thread)"
	@echo "  make valgrind_test     - Kiểm tra bộ nhớ (unit test)"
	@echo "  make clean        - Xóa các file build"
	@echo "  make help         - Hiển thị trợ giúp này"
