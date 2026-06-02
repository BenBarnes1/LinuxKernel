# Makefile cho dự án Math Utils Library
# Mô tả: Tự động hóa việc biên dịch, copy file .so và chạy ldconfig
# Tuân thủ chuẩn C11

# Các biến cấu hình
CC := gcc
CFLAGS := -Wall -Wextra -std=c11 -fPIC -I./include
LDFLAGS := -shared

# Các biến cho debug/sanitizer
DEBUG_FLAGS := -g -O0 -DDEBUG
ASAN_FLAGS := -fsanitize=address -fsanitize=undefined -g -O1
VALGRIND_FLAGS := -g -O0

# Các tệp nguồn và đối tượng
LIB_SOURCES := src/math_utils.c
LIB_OBJECT := $(LIB_SOURCES:.c=.o)
LIB_NAME := libmath_utils.so
LIB_PATH := ./lib/$(LIB_NAME)

# Chương trình chính
MAIN_SOURCE := src/main.c
MAIN_OBJECT := src/main.o
MAIN_EXECUTABLE := ./bin/math_app
BIN_DIR := ./bin

# Chương trình test
TEST_SOURCE := test/test_math_utils.c
TEST_OBJECT := test/test_math_utils.o
TEST_EXECUTABLE := ./bin/test_math_utils
TEST_WITH_ASAN := ./bin/test_math_utils_asan

# Đường dẫn cài đặt thư viện hệ thống
INSTALL_PATH := /usr/lib
LIB_INSTALL_PATH := $(INSTALL_PATH)/$(LIB_NAME)

# Các mục tiêu phony
.PHONY: all build test test_asan clean install uninstall help valgrind asan

# Mục tiêu mặc định
all: build test

# Tạo thư mục bin nếu chưa tồn tại
$(BIN_DIR):
	@mkdir -p $(BIN_DIR)

# Biên dịch object file cho thư viện
%.o: %.c
	@echo "[CC] Biên dịch $<..."
	@$(CC) $(CFLAGS) -c $< -o $@

# Tạo shared library
$(LIB_PATH): $(LIB_OBJECT) | $(BIN_DIR)
	@echo "[LD] Tạo shared library $(LIB_NAME)..."
	@$(CC) $(LDFLAGS) -o $(LIB_PATH) $(LIB_OBJECT)
	@echo "✓ Shared library được tạo: $(LIB_PATH)"

# Tạo chương trình chính
$(MAIN_EXECUTABLE): $(MAIN_OBJECT) $(LIB_PATH) | $(BIN_DIR)
	@echo "[LD] Liên kết $(MAIN_EXECUTABLE)..."
	@$(CC) -o $(MAIN_EXECUTABLE) $(MAIN_OBJECT) -L./lib -lmath_utils -Wl,-rpath,./lib
	@echo "✓ Chương trình chính được tạo: $(MAIN_EXECUTABLE)"

# Tạo chương trình test
$(TEST_EXECUTABLE): $(TEST_OBJECT) $(LIB_PATH) | $(BIN_DIR)
	@echo "[LD] Liên kết $(TEST_EXECUTABLE)..."
	@$(CC) -o $(TEST_EXECUTABLE) $(TEST_OBJECT) -L./lib -lmath_utils -Wl,-rpath,./lib -lm
	@echo "✓ Chương trình test được tạo: $(TEST_EXECUTABLE)"

# Tạo test với AddressSanitizer
$(TEST_WITH_ASAN): test/test_math_utils.c $(LIB_PATH) | $(BIN_DIR)
	@echo "[CC] Biên dịch test với AddressSanitizer..."
	@$(CC) $(CFLAGS) $(ASAN_FLAGS) -o $(TEST_WITH_ASAN) test/test_math_utils.c -L./lib -lmath_utils -Wl,-rpath,./lib -lm
	@echo "✓ Test với AddressSanitizer được tạo: $(TEST_WITH_ASAN)"

# Mục tiêu build
build: $(LIB_PATH) $(MAIN_EXECUTABLE)
	@echo "\n✓ Build hoàn tất thành công!"

# Mục tiêu test
test: $(TEST_EXECUTABLE)
	@echo "\n════════════════════════════════════════════════════"
	@echo "Chạy unit test..."
	@echo "════════════════════════════════════════════════════\n"
	@LD_LIBRARY_PATH=./lib:$$LD_LIBRARY_PATH $(TEST_EXECUTABLE)
	@echo "\n════════════════════════════════════════════════════"

# Mục tiêu test với AddressSanitizer
test_asan: $(TEST_WITH_ASAN)
	@echo "\n════════════════════════════════════════════════════"
	@echo "Chạy unit test với AddressSanitizer..."
	@echo "════════════════════════════════════════════════════\n"
	@LD_LIBRARY_PATH=./lib:$$LD_LIBRARY_PATH $(TEST_WITH_ASAN)
	@echo "\n════════════════════════════════════════════════════"

# Mục tiêu cài đặt (yêu cầu sudo)
install: $(LIB_PATH)
	@echo "\n════════════════════════════════════════════════════"
	@echo "Cài đặt thư viện vào hệ thống..."
	@echo "════════════════════════════════════════════════════\n"
	@if [ ! -w $(INSTALL_PATH) ]; then \
		echo "✓ Yêu cầu quyền sudo để cài đặt..."; \
		sudo cp $(LIB_PATH) $(LIB_INSTALL_PATH); \
		echo "✓ Thư viện đã được copy vào $(INSTALL_PATH)"; \
		sudo ldconfig; \
		echo "✓ Chạy ldconfig để cập nhật cache"; \
	else \
		cp $(LIB_PATH) $(LIB_INSTALL_PATH); \
		echo "✓ Thư viện đã được copy vào $(INSTALL_PATH)"; \
		ldconfig; \
		echo "✓ Chạy ldconfig để cập nhật cache"; \
	fi
	@echo "\n════════════════════════════════════════════════════"

# Mục tiêu gỡ cài đặt
uninstall:
	@echo "\n════════════════════════════════════════════════════"
	@echo "Gỡ cài đặt thư viện từ hệ thống..."
	@echo "════════════════════════════════════════════════════\n"
	@if [ -f $(LIB_INSTALL_PATH) ]; then \
		if [ ! -w $(INSTALL_PATH) ]; then \
			echo "✓ Yêu cầu quyền sudo để gỡ cài đặt..."; \
			sudo rm -f $(LIB_INSTALL_PATH); \
			echo "✓ Thư viện đã được xóa"; \
			sudo ldconfig; \
			echo "✓ Chạy ldconfig để cập nhật cache"; \
		else \
			rm -f $(LIB_INSTALL_PATH); \
			echo "✓ Thư viện đã được xóa"; \
			ldconfig; \
			echo "✓ Chạy ldconfig để cập nhật cache"; \
		fi \
	else \
		echo "! Thư viện không được cài đặt"; \
	fi
	@echo "\n════════════════════════════════════════════════════"

# Mục tiêu chạy Valgrind
valgrind: $(TEST_EXECUTABLE)
	@echo "\n════════════════════════════════════════════════════"
	@echo "Chạy Valgrind để kiểm tra rò rỉ bộ nhớ..."
	@echo "════════════════════════════════════════════════════\n"
	@echo "Lệnh: valgrind --leak-check=full --show-leak-kinds=all \\"
	@echo "  --track-origins=yes --verbose LD_LIBRARY_PATH=./lib $(TEST_EXECUTABLE)\n"
	@LD_LIBRARY_PATH=./lib:$$LD_LIBRARY_PATH valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose $(TEST_EXECUTABLE)
	@echo "\n════════════════════════════════════════════════════"

# Mục tiêu chạy ASAN (AddressSanitizer)
asan: test_asan
	@echo "✓ AddressSanitizer test hoàn tất"

# Mục tiêu clean
clean:
	@echo "Xóa các tệp được tạo..."
	@rm -f $(LIB_OBJECT) $(MAIN_OBJECT) $(TEST_OBJECT)
	@rm -f $(LIB_PATH) $(MAIN_EXECUTABLE) $(TEST_EXECUTABLE) $(TEST_WITH_ASAN)
	@rm -rf $(BIN_DIR)
	@echo "✓ Clean hoàn tất"

# Mục tiêu run chương trình chính
run: $(MAIN_EXECUTABLE)
	@echo "\n════════════════════════════════════════════════════"
	@echo "Chạy chương trình Math Calculator..."
	@echo "════════════════════════════════════════════════════\n"
	@LD_LIBRARY_PATH=./lib:$$LD_LIBRARY_PATH $(MAIN_EXECUTABLE)

# Mục tiêu help
help:
	@echo ""
	@echo "╔════════════════════════════════════════════════════╗"
	@echo "║         MATH_UTILS LIBRARY - MAKEFILE             ║"
	@echo "╠════════════════════════════════════════════════════╣"
	@echo "║  Các lệnh make sẵn có:                            ║"
	@echo "╠════════════════════════════════════════════════════╣"
	@echo "║  make              - Build & chạy test (mặc định) ║"
	@echo "║  make build        - Chỉ build thư viện           ║"
	@echo "║  make test         - Chạy unit test               ║"
	@echo "║  make test_asan    - Test với AddressSanitizer    ║"
	@echo "║  make valgrind     - Kiểm tra rò rỉ bộ nhớ        ║"
	@echo "║  make run          - Chạy chương trình chính      ║"
	@echo "║  make install      - Cài đặt .so vào /usr/lib     ║"
	@echo "║  make uninstall    - Gỡ cài đặt từ /usr/lib       ║"
	@echo "║  make clean        - Xóa các tệp được tạo         ║"
	@echo "║  make help         - Hiển thị trợ giúp này        ║"
	@echo "╚════════════════════════════════════════════════════╝"
	@echo ""

# Cấu hình để không xóa các tệp trung gian
.SECONDARY: $(LIB_OBJECT) $(MAIN_OBJECT) $(TEST_OBJECT)
