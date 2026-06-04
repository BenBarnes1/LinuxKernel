#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

void safe_unlink(const char *path) {
    if (unlink(path) == 0) {
        printf("[+] Đã xóa file: %s\n", path);
    } else {
        printf("[-] Bỏ qua (không tồn tại): %s\n", path);
    }
}

void safe_rmdir(const char *path) {
    if (rmdir(path) == 0) {
        printf("[+] Đã xóa thư mục: %s\n", path);
    } else {
        printf("[-] Không thể xóa thư mục (có thể không rỗng hoặc không tồn tại): %s\n", path);
    }
}

int main(void) {
    if (geteuid() != 0) {
        fprintf(stderr, "\n[X] LỖI: Bạn phải chạy trình gỡ cài đặt bằng sudo (Root)!\n");
        exit(EXIT_FAILURE);
    }

    printf("=== GỠ CÀI ĐẶT MY_APP ===\n");

    // Xóa file trước
    safe_unlink("/opt/myapp/bin/main_app");
    safe_unlink("/opt/myapp/lib/libmy_lib.so");
    safe_unlink("/etc/myapp/app.conf");

    // Xóa thư mục sau (Thư mục phải rỗng mới xóa được)
    safe_rmdir("/opt/myapp/bin");
    safe_rmdir("/opt/myapp/lib");
    safe_rmdir("/opt/myapp");
    safe_rmdir("/etc/myapp");

    printf("\n[+] ĐÃ GỠ CÀI ĐẶT SẠCH SẼ!\n");
    return EXIT_SUCCESS;
}
