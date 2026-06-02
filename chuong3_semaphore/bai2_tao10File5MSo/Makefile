# Makefile cho bài tập Multithread và Valgrind
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -lpthread
SRC_DIR = src
BUILD_DIR = build
BIN_DIR = bin

TARGETS = $(BIN_DIR)/generate_files $(BIN_DIR)/single_thread $(BIN_DIR)/multi_thread $(BIN_DIR)/unit_test

.PHONY: all clean generate test valgrind-single valgrind-multi help

all: $(TARGETS)

# Build các chương trình
$(BIN_DIR)/generate_files: $(SRC_DIR)/generate_files.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BIN_DIR)/single_thread: $(SRC_DIR)/single_thread.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BIN_DIR)/multi_thread: $(SRC_DIR)/multi_thread.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BIN_DIR)/unit_test: $(SRC_DIR)/unit_test.c | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $<

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

# Tạo files dữ liệu
generate: $(BIN_DIR)/generate_files
	$(BIN_DIR)/generate_files

# Chạy unit test
test: $(BIN_DIR)/unit_test
	$(BIN_DIR)/unit_test

# Chạy single thread và đo thời gian
run-single: $(BIN_DIR)/single_thread
	@echo "=== Chạy Single Thread ==="
	$(BIN_DIR)/single_thread

# Chạy multi thread và đo thời gian
run-multi: $(BIN_DIR)/multi_thread
	@echo "=== Chạy Multi Thread ==="
	$(BIN_DIR)/multi_thread

# Chạy cả hai và so sánh
compare: $(BIN_DIR)/single_thread $(BIN_DIR)/multi_thread
	@echo "=== So sánh Single Thread vs Multi Thread ==="
	@echo ""
	@echo "Thực hiện Single Thread..."
	@time $(BIN_DIR)/single_thread
	@echo ""
	@echo "Thực hiện Multi Thread..."
	@time $(BIN_DIR)/multi_thread

# Kiểm tra memory leak với Valgrind cho single thread
valgrind-single: $(BIN_DIR)/single_thread
	@echo "=== Kiểm tra Memory Leak - Single Thread ==="
	valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose \
		$(BIN_DIR)/single_thread 2>&1 | tee valgrind_single.log

# Kiểm tra memory leak với Valgrind cho multi thread
valgrind-multi: $(BIN_DIR)/multi_thread
	@echo "=== Kiểm tra Memory Leak - Multi Thread ==="
	valgrind --leak-check=full --show-leak-kinds=all \
		--track-origins=yes --verbose \
		--suppressions=/usr/share/valgrind/default.supp \
		$(BIN_DIR)/multi_thread 2>&1 | tee valgrind_multi.log

# Thread sanitizer cho multi thread (nếu có)
tsan-multi: $(SRC_DIR)/multi_thread.c
	$(CC) -g -O1 -fsanitize=thread -fPIC -lpthread \
		-o $(BIN_DIR)/multi_thread_tsan $<
	$(BIN_DIR)/multi_thread_tsan

# Xóa tất cả các files được tạo
clean:
	rm -rf $(BIN_DIR)/* $(BUILD_DIR)/*
	rm -f *.o core core.* .*.swp
	rm -f valgrind_single.log valgrind_multi.log
	rm -f file_*.txt

help:
	@echo "Các lệnh có sẵn:"
	@echo "  make all              - Build tất cả các chương trình"
	@echo "  make generate         - Tạo 10 files dữ liệu"
	@echo "  make test             - Chạy unit test"
	@echo "  make run-single       - Chạy single thread"
	@echo "  make run-multi        - Chạy multi thread"
	@echo "  make compare          - Chạy cả hai và so sánh thời gian"
	@echo "  make valgrind-single  - Kiểm tra memory leak (single thread)"
	@echo "  make valgrind-multi   - Kiểm tra memory leak (multi thread)"
	@echo "  make tsan-multi       - Chạy thread sanitizer"
	@echo "  make clean            - Xóa các file được tạo"
	@echo "  make help             - Hiển thị trợ giúp này"
