#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    const char *filepath = "/tmp/ex1_test_file.txt";
    const char *data = "0123456789_HELLO_LINUX";
    
    printf("=== BÀI 1: TẠO VÀ DỊCH CHUYỂN CON TRỎ FILE ===\n");
    
    // Tạo và ghi file
    int fd = open(filepath, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd == -1) { perror("Lỗi open (ghi)"); exit(EXIT_FAILURE); }
    
    if (write(fd, data, strlen(data)) == -1) {
        perror("Lỗi write"); close(fd); exit(EXIT_FAILURE);
    }
    printf("[+] Đã tạo và ghi chuỗi '%s' vào %s\n", data, filepath);
    close(fd);

    // Mở lại để đọc từ vị trí bất kỳ (Vị trí byte số 11)
    fd = open(filepath, O_RDONLY);
    if (fd == -1) { perror("Lỗi open (đọc)"); exit(EXIT_FAILURE); }

    off_t offset = 11; // Dịch đến chữ "HELLO"
    if (lseek(fd, offset, SEEK_SET) == -1) {
        perror("Lỗi lseek"); close(fd); exit(EXIT_FAILURE);
    }

    char buffer[20];
    memset(buffer, 0, sizeof(buffer));
    if (read(fd, buffer, 5) == -1) { // Chỉ đọc 5 ký tự
        perror("Lỗi read"); close(fd); exit(EXIT_FAILURE);
    }

    printf("[+] Dữ liệu đọc được từ byte thứ %ld: %s\n", offset, buffer);
    close(fd);
    return EXIT_SUCCESS;
}
