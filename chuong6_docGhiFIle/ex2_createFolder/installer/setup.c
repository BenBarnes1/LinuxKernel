#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>
#include <errno.h>

void create_dir(const char *path, mode_t mode) {
    struct stat st = {0};
    if (stat(path, &st) == -1) {
        if (mkdir(path, mode) == 0) {
            printf("[+] Đã tạo thư mục: %s\n", path);
        } else {
            perror("[-] Lỗi tạo thư mục");
            exit(EXIT_FAILURE);
        }
    } else {
        printf("[*] Thư mục đã tồn tại: %s\n", path);
    }
}

void copy_file(const char *src, const char *dest, mode_t mode) {
    int fd_src = open(src, O_RDONLY);
    if (fd_src == -1) {
        printf("[-] Không tìm thấy file nguồn: %s. Hãy chạy 'make all' trước!\n", src);
        exit(EXIT_FAILURE);
    }

    int fd_dest = open(dest, O_CREAT | O_WRONLY | O_TRUNC, mode);
    if (fd_dest == -1) {
        perror("[-] Lỗi mở file đích để ghi");
        close(fd_src);
        exit(EXIT_FAILURE);
    }

    char buffer[4096];
    ssize_t bytes_read, bytes_written;
    while ((bytes_read = read(fd_src, buffer, sizeof(buffer))) > 0) {
        bytes_written = write(fd_dest, buffer, bytes_read);
        if (bytes_written != bytes_read) {
            perror("[-] Lỗi ghi dữ liệu");
            close(fd_src); close(fd_dest); exit(EXIT_FAILURE);
        }
    }

    // Cấp quyền tường minh sau khi copy xong
    fchmod(fd_dest, mode);
    
    printf("[+] Copy thành công: %s -> %s\n", src, dest);
    close(fd_src);
    close(fd_dest);
}

int main(void) {
    if (geteuid() != 0) {
        fprintf(stderr, "\n[X] LỖI CHÍ MẠNG: Bạn phải chạy trình cài đặt bằng sudo (Root)!\n");
        fprintf(stderr, "    Gõ lệnh: sudo ./build/setup\n\n");
        exit(EXIT_FAILURE);
    }

    printf("=== BẮT ĐẦU CÀI ĐẶT MY_APP ===\n");

    // Tạo các thư mục hệ thống
    create_dir("/opt/myapp", 0755);
    create_dir("/opt/myapp/bin", 0755);
    create_dir("/opt/myapp/lib", 0755);
    create_dir("/etc/myapp", 0755);

    // Copy file vào đúng vị trí
    copy_file("build/main_app", "/opt/myapp/bin/main_app", 0755); // File thực thi (rwxr-xr-x)
    copy_file("build/libmy_lib.so", "/opt/myapp/lib/libmy_lib.so", 0755); // Thư viện động
    copy_file("config/app.conf", "/etc/myapp/app.conf", 0644); // File config (rw-r--r--)

    printf("\n[+] CÀI ĐẶT THÀNH CÔNG!\n");
    printf("👉 Bạn có thể chạy ứng dụng bằng lệnh: /opt/myapp/bin/main_app\n");
    
    return EXIT_SUCCESS;
}
