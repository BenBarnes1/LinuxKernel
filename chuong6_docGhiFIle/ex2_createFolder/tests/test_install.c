#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>

void check_file(const char *path) {
    if (access(path, F_OK) == 0) {
        printf("[PASS] Đã tìm thấy: %s\n", path);
    } else {
        printf("[FAIL] Mất tích: %s (Hãy chạy setup trước)\n", path);
    }
}

int main(void) {
    printf("=== KIỂM TRA TÍNH TOÀN VẸN CỦA GÓI CÀI ĐẶT ===\n");
    check_file("/opt/myapp/bin/main_app");
    check_file("/opt/myapp/lib/libmy_lib.so");
    check_file("/etc/myapp/app.conf");
    return EXIT_SUCCESS;
}
