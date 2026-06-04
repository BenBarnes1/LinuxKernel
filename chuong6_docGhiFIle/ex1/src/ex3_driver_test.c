#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define DEVICE_PATH "/dev/misc-module"

int main(void) {
    printf("=== BÀI 3: GIAO TIẾP VỚI KERNEL MODULE ===\n");

    int fd = open(DEVICE_PATH, O_RDWR);
    if (fd == -1) {
        perror("Lỗi open device");
        printf("\n[!] LỜI NHẮC: Bạn đã load driver và cấp quyền chưa?\n");
        printf("    Gõ lệnh: sudo insmod module/misc-module.ko\n");
        printf("    Gõ lệnh: sudo chmod 666 %s\n", DEVICE_PATH);
        exit(EXIT_FAILURE);
    }

    const char *msg = "Hello Kernel";
    printf("[+] Đang gửi dữ liệu xuống Kernel: '%s'\n", msg);
    if (write(fd, msg, strlen(msg)) == -1) {
        perror("Lỗi write xuống Driver");
        close(fd);
        exit(EXIT_FAILURE);
    }

    char buffer[100];
    memset(buffer, 0, sizeof(buffer));
    printf("[+] Đang đợi đọc phản hồi từ Kernel...\n");
    
    if (read(fd, buffer, sizeof(buffer) - 1) == -1) {
        perror("Lỗi read từ Driver");
        close(fd);
        exit(EXIT_FAILURE);
    }

    printf("[+] Kernel trả về: %s\n", buffer);
    
    close(fd);
    return EXIT_SUCCESS;
}
