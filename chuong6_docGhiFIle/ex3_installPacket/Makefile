CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -g
BUILD_DIR = bin
SRC_DIR = src

all: dir app

dir:
	mkdir -p $(BUILD_DIR)

app: $(SRC_DIR)/main.c $(SRC_DIR)/fs_builder.c $(SRC_DIR)/fs_scanner.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/fs_app $^

test: tests/test_permissions.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/test_permissions $^
	./$(BUILD_DIR)/test_permissions

clean:
	@echo "[*] Đang mở khóa các thư mục để dọn dẹp..."
	@chmod -R 777 "Test folder" 2>/dev/null || true
	rm -rf $(BUILD_DIR)/* "Test folder"
