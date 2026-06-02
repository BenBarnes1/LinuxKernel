#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_FILES 10
#define NUM_NUMBERS 5000000  // 5 triệu số
#define FILENAME_MAX_LEN 20

/**
 * Hàm tạo ra 10 files, mỗi file chứa 5 triệu số ngẫu nhiên có 1 chữ số (0-9)
 */
int generate_files(void) {
    FILE *fp;
    char filename[FILENAME_MAX_LEN];
    int i, j;
    int random_number;
    
    printf("=== Bắt đầu tạo 10 files ===\n");
    printf("Mỗi file chứa %d số ngẫu nhiên (0-9)\n\n", NUM_NUMBERS);
    
    // Khởi tạo seed cho random number generator
    srand((unsigned int)time(NULL));
    
    for (i = 1; i <= NUM_FILES; i++) {
        snprintf(filename, FILENAME_MAX_LEN, "file_%d.txt", i);
        
        fp = fopen(filename, "w");
        if (fp == NULL) {
            fprintf(stderr, "Lỗi: Không thể mở file %s để ghi\n", filename);
            return 1;
        }
        
        printf("Đang tạo file: %s ... ", filename);
        fflush(stdout);
        
        // Ghi 5 triệu số vào file
        for (j = 0; j < NUM_NUMBERS; j++) {
            random_number = rand() % 10;  // Số từ 0-9
            fprintf(fp, "%d\n", random_number);
        }
        
        if (fclose(fp) != 0) {
            fprintf(stderr, "Lỗi: Không thể đóng file %s\n", filename);
            return 1;
        }
        
        printf("Hoàn tất\n");
    }
    
    printf("\n=== Tạo xong tất cả 10 files ===\n\n");
    return 0;
}

int main(void) {
    int result = generate_files();
    
    if (result != 0) {
        fprintf(stderr, "Quá trình tạo files thất bại\n");
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}
