#define _GNU_SOURCE
#include "fs_scanner.h"
#include <sys/stat.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Kiểm tra Read-Only: Trả về 1 nếu KHÔNG CÓ bit Write nào (0222) được bật
int is_readonly(mode_t mode) {
    return !(mode & 0222); 
}

// Đệ quy duyệt thư mục
void find_readonly_files(const char *path) {
    DIR *dir = opendir(path);
    if (!dir) return;

    struct dirent *entry;
    struct stat st;
    char full_path[1024];

    while ((entry = readdir(dir)) != NULL) {
        // Bỏ qua current dir và parent dir
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);

        if (stat(full_path, &st) == -1) continue;

        if (S_ISDIR(st.st_mode)) {
            // Mở khóa thư mục con để duyệt đệ quy
            chmod(full_path, 0775);
            find_readonly_files(full_path);
            chmod(full_path, 0664); // Khóa lại như cũ
        } else if (S_ISREG(st.st_mode)) {
            if (is_readonly(st.st_mode)) {
                printf("   👉 [Read-Only File Phát hiện]: %s\n", full_path);
            }
        }
    }
    closedir(dir);
}

void prepare_and_scan(void) {
    printf("\n[*] BƯỚC 2: Bắt đầu duyệt tìm file Read-only...\n");
    // Vì thư mục gốc đang bị khóa (0664), opendir sẽ báo Permission Denied.
    // Ta phải cấp lại quyền Execute (0775) tạm thời để chui vào duyệt
    if (chmod("Test folder", 0775) == -1) {
        perror("[-] Không thể mở khóa thư mục để duyệt");
        return;
    }
    
    find_readonly_files("Test folder");
    
    // Quét xong thì khóa lại trả hiện trạng ban đầu
    chmod("Test folder", 0664);
    printf("[+] Đã quét xong và khóa thư mục lại như cũ.\n");
}
