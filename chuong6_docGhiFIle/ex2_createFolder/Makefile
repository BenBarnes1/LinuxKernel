CC = gcc
CFLAGS = -Wall -Wextra -std=gnu99 -g
BUILD_DIR = build

all: dir lib app setup uninstall

dir:
	mkdir -p $(BUILD_DIR)

# Compile Shared Library
lib: lib/my_lib.c
	$(CC) $(CFLAGS) -fPIC -shared -o $(BUILD_DIR)/libmy_lib.so lib/my_lib.c

# Compile App (Link với thư viện và chỉ định rpath)
app: src/main_app.c lib
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/main_app src/main_app.c -L./$(BUILD_DIR) -lmy_lib -Wl,-rpath=/opt/myapp/lib

setup: installer/setup.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/setup installer/setup.c

uninstall: installer/uninstall.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/uninstall installer/uninstall.c

test: tests/test_install.c
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/test_install tests/test_install.c
	./$(BUILD_DIR)/test_install

# Đóng gói toàn bộ thành 1 file tar.gz để distribute
package: all
	tar -czvf myapp-release.tar.gz $(BUILD_DIR)/ config/ docs/README.md

clean:
	rm -rf $(BUILD_DIR)/* myapp-release.tar.gz
