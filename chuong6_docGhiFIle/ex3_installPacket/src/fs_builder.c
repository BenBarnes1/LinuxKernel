#define _GNU_SOURCE
#include "fs_builder.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

void create_tree(void) {
    // Tắt cơ chế tự động trừ quyền của hệ điều hành
    umask(0); 

    printf("[*] BƯỚC 1: Đang tạo cây thư mục...\n");
    // Tạo thư mục tạm thời với quyền 0775 (có quyền Execute 'x' để chui vào trong)
    if (mkdir("Test folder", 0775) == -1) {
        perror("[-] Lỗi tạo 'Test folder' (Có thể đã tồn tại)");
    }
    if (mkdir("Test folder/Test1", 0775) == -1) {
        perror("[-] Lỗi tạo 'Test1'");
    }

    // Tạo file efg (rw-rw-r-- = 0664)
    int fd_efg = open("Test folder/efg", O_CREAT | O_WRONLY, 0664);
    if (fd_efg != -1) close(fd_efg);

    // Tạo file abc (r--r--r-- = 0444)
    int fd_abc = open("Test folder/Test1/abc", O_CREAT | O_WRONLY, 0444);
    if (fd_abc != -1) close(fd_abc);
    
    printf("[+] Đã tạo xong các file với quyền chuẩn.\n");

    // SẬP BẪY: Giáng quyền của thư mục xuống 0664 theo đúng hình vẽ yêu cầu
    // Lúc này các thư mục sẽ mất quyền 'x', không ai chui vào được nữa
    chmod("Test folder/Test1", 0664);
    chmod("Test folder", 0664);
    printf("[+] Đã khóa quyền Execute (x) của thư mục về 0664 (rw-rw-r--).\n");
}
