#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../lib/my_lib.h"

#define CONFIG_PATH "/etc/myapp/app.conf"

int main(void) {
    printf("=== KHỞI ĐỘNG ỨNG DỤNG ===\n");
    
    // 1. Gọi hàm từ thư viện động (.so)
    print_system_info();

    // 2. Đọc cấu hình từ hệ thống
    FILE *fp = fopen(CONFIG_PATH, "r");
    if (fp == NULL) {
        printf("[-] Lỗi: Không tìm thấy file config tại %s\n", CONFIG_PATH);
        printf("[-] Bạn đã chạy file setup bằng sudo chưa?\n");
        return EXIT_FAILURE;
    }

    printf("[+] Đã đọc file config thành công:\n");
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        printf("    %s", line);
    }
    fclose(fp);

    printf("=== ỨNG DỤNG CHẠY THÀNH CÔNG ===\n");
    return EXIT_SUCCESS;
}
