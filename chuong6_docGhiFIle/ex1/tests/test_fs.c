#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>

#define ASSERT_EQ_STR(actual, expected, msg) \
    do { \
        if (strcmp((actual), (expected)) != 0) { \
            printf("FAIL: %s (got '%s', expected '%s')\n", msg, actual, expected); \
        } else { \
            printf("PASS: %s\n", msg); \
        } \
    } while(0)

void test_regular_file_io() {
    const char *path = "/tmp/test_ai_file.txt";
    const char *test_data = "UNIT_TEST_DATA";
    char buffer[50] = {0};

    // Test Write
    int fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) { printf("FAIL: Không thể tạo file test.\n"); return; }
    write(fd, test_data, strlen(test_data));
    close(fd);

    // Test Read
    fd = open(path, O_RDONLY);
    read(fd, buffer, strlen(test_data));
    close(fd);

    ASSERT_EQ_STR(buffer, test_data, "Kiểm tra Đọc/Ghi dữ liệu File Thông thường");
}

void test_directory_fail() {
    // Cố tình mở thư mục không tồn tại để test bắt lỗi
    DIR *dir = opendir("/thu_muc_ma_q/");
    if (dir == NULL) {
        printf("PASS: Bắt thành công lỗi mở thư mục không tồn tại.\n");
    } else {
        printf("FAIL: Lỗi logic, mở được thư mục ảo tưởng.\n");
        closedir(dir);
    }
}

int main(void) {
    printf("=== CHẠY UNIT TEST HỆ THỐNG FILE ===\n");
    test_regular_file_io();
    test_directory_fail();
    return EXIT_SUCCESS;
}
