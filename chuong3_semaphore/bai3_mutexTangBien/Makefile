# ============================================================================
# MAKEFILE - Build Bài 1 Mutex
# ============================================================================
# Mô tả:
# - Biên dịch 2 file C thành 2 thực thi riêng biệt
# - Link với -lpthread để sử dụng pthread library
# - Hỗ trợ debugging với Valgrind/Helgrind
# ============================================================================

# Compiler và flags
CC       := gcc
CFLAGS   := -Wall -Wextra -O0 -g -std=c99 -Iinclude
LDFLAGS  := -lpthread

# Đường dẫn
SRC_DIR  := src
BIN_DIR  := bin
INC_DIR  := include

# Tên các file source
SRC_MAIN   := $(SRC_DIR)/bai1_mutex_main.c
SRC_TEST   := $(SRC_DIR)/bai1_mutex_test.c

# Tên các file thực thi
BIN_MAIN   := $(BIN_DIR)/bai1_mutex
BIN_TEST   := $(BIN_DIR)/bai1_mutex_test

# ============================================================================
# TARGET MẶC ĐỊNH
# ============================================================================
.PHONY: all clean help run test debug helgrind valgrind

# Mục tiêu mặc định: biên dịch tất cả
all: $(BIN_MAIN) $(BIN_TEST)
	@echo ""
	@echo "✓ Biên dịch thành công!"
	@echo "  - $(BIN_MAIN): Chương trình chính"
	@echo "  - $(BIN_TEST): Unit test"
	@echo ""
	@echo "Để chạy: make run hoặc make test"
	@echo ""

# ============================================================================
# BIÊN DỊCH
# ============================================================================

# Build chương trình chính
$(BIN_MAIN): $(SRC_MAIN)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)
	@echo "✓ Biên dịch $(BIN_MAIN) thành công"

# Build unit test
$(BIN_TEST): $(SRC_TEST)
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)
	@echo "✓ Biên dịch $(BIN_TEST) thành công"

# ============================================================================
# CHẠY CHƯƠNG TRÌNH
# ============================================================================

# Chạy chương trình chính
run: $(BIN_MAIN)
	@echo ""
	@echo "════════════════════════════════════════════════════"
	@echo "Chạy: $(BIN_MAIN)"
	@echo "════════════════════════════════════════════════════"
	@echo ""
	./$(BIN_MAIN)

# Chạy unit test
test: $(BIN_TEST)
	@echo ""
	@echo "════════════════════════════════════════════════════"
	@echo "Chạy: $(BIN_TEST)"
	@echo "════════════════════════════════════════════════════"
	@echo ""
	./$(BIN_TEST)

# ============================================================================
# DEBUG VỚI VALGRIND
# ============================================================================

# Kiểm tra rò rỉ bộ nhớ (Memory Leak)
# Valgrind là công cụ để phát hiện các lỗi bộ nhớ như:
# - Use-after-free
# - Memory leaks
# - Double free
# - Etc.
valgrind: $(BIN_MAIN)
	@echo ""
	@echo "════════════════════════════════════════════════════"
	@echo "Valgrind - Kiểm tra rò rỉ bộ nhớ: $(BIN_MAIN)"
	@echo "════════════════════════════════════════════════════"
	@echo ""
	@echo "Ghi chú:"
	@echo "  --leak-check=full: Kiểm tra rò rỉ bộ nhớ hoàn toàn"
	@echo "  --show-leak-kinds=all: Hiển thị tất cả loại rò rỉ"
	@echo "  --track-origins=yes: Theo dõi nguồn gốc của giá trị"
	@echo ""
	valgrind \
		--leak-check=full \
		--show-leak-kinds=all \
		--track-origins=yes \
		--verbose \
		./$(BIN_MAIN)

# ============================================================================
# DEBUG VỚI HELGRIND (DETECT RACE CONDITION)
# ============================================================================

# Helgrind là công cụ của Valgrind để phát hiện xung đột trong multi-threading
# Nó kiểm tra:
# - Data races (Race condition)
# - Misuse của synchronization primitives
# - Deadlocks
helgrind: $(BIN_MAIN)
	@echo ""
	@echo "════════════════════════════════════════════════════"
	@echo "Helgrind - Phát hiện Race Condition: $(BIN_MAIN)"
	@echo "════════════════════════════════════════════════════"
	@echo ""
	@echo "Ghi chú:"
	@echo "  Helgrind sẽ kiểm tra các lỗi liên quan đến threading:"
	@echo "  - Truy cập dữ liệu từ nhiều thread mà không synchronize"
	@echo "  - Misuse của mutex, semaphore, barriers..."
	@echo "  - Potential deadlock"
	@echo ""
	@echo "! Cảnh báo: Helgrind có thể chạy rất chậm"
	@echo ""
	valgrind --tool=helgrind ./$(BIN_MAIN)

# ============================================================================
# DỌN DẸP
# ============================================================================

# Xóa các file thực thi và object file
clean:
	@echo "Dọn dẹp các file biên dịch..."
	rm -rf $(BIN_DIR)
	@echo "✓ Dọn dẹp xong"

# ============================================================================
# HELP
# ============================================================================

help:
	@echo ""
	@echo "════════════════════════════════════════════════════"
	@echo "MAKEFILE - HƯỚNG DẪN SỬ DỤNG"
	@echo "════════════════════════════════════════════════════"
	@echo ""
	@echo "Cấu trúc thư mục:"
	@echo "  src/        - Chứa source code"
	@echo "  bin/        - Chứa file thực thi"
	@echo "  include/    - Chứa header files"
	@echo ""
	@echo "Các lệnh có sẵn:"
	@echo "  make all       - Biên dịch tất cả (mặc định)"
	@echo "  make clean     - Xóa các file thực thi"
	@echo "  make run       - Chạy chương trình chính"
	@echo "  make test      - Chạy unit test"
	@echo "  make valgrind  - Kiểm tra rò rỉ bộ nhớ"
	@echo "  make helgrind  - Phát hiện race condition"
	@echo "  make help      - Hiển thị trợ giúp này"
	@echo ""
	@echo "Ví dụ sử dụng:"
	@echo "  $ make           # Biên dịch"
	@echo "  $ make run       # Chạy chương trình"
	@echo "  $ make test      # Chạy test"
	@echo "  $ make valgrind  # Kiểm tra bộ nhớ"
	@echo "  $ make helgrind  # Kiểm tra race condition"
	@echo "  $ make clean     # Dọn dẹp"
	@echo ""

# ============================================================================
# PHONY TARGETS
# ============================================================================

.PHONY: all clean help run test valgrind helgrind

