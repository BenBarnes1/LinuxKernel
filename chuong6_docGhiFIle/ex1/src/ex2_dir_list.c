#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <time.h>

#define TARGET_DIR "/tmp"

int main(void) {
    DIR *dir;
    struct dirent *entry;
    struct stat file_stat;
    char path_buffer[1024];

    printf("=== BÀI 2: DUYỆT THƯ MỤC VÀ XEM METADATA ===\n");
    printf("Đang đọc thư mục: %s\n\n", TARGET_DIR);

    dir = opendir(TARGET_DIR);
    if (dir == NULL) {
        perror("Lỗi opendir");
        exit(EXIT_FAILURE);
    }

    printf("%-30s | %-12s | %s\n", "Tên File", "Size (Bytes)", "Thời gian sửa đổi");
    printf("-----------------------------------------------------------------------\n");

    while ((entry = readdir(dir)) != NULL) {
        // Bỏ qua thư mục . và ..
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        // ÉP BUỘC: Phải nối chuỗi thư mục với tên file
        snprintf(path_buffer, sizeof(path_buffer), "%s/%s", TARGET_DIR, entry->d_name);

        if (stat(path_buffer, &file_stat) == -1) {
            // Có thể file bị xóa giữa chừng hoặc lỗi permission
            continue; 
        }

        // Format thời gian
        char time_str[20];
        struct tm *tm_info = localtime(&file_stat.st_mtime);
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", tm_info);

        printf("%-30s | %-12ld | %s\n", entry->d_name, file_stat.st_size, time_str);
    }

    closedir(dir);
    return EXIT_SUCCESS;
}
