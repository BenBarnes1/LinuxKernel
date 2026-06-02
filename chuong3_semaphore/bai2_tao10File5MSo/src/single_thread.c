#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_FILES 10
#define FILENAME_MAX_LEN 20

/**
 * Đọc tuần tự 10 files và tính tổng các số
 */
long long read_files_sequential(void) {
    FILE *fp;
    char filename[FILENAME_MAX_LEN];
    int i;
    int number;
    long long total_sum = 0;
    int odd_count = 0;
    int count_numbers = 0;
    
    printf("=== Chế độ Single Thread ===\n");
    printf("Đang đọc tuần tự 10 files...\n\n");
    
    for (i = 1; i <= NUM_FILES; i++) {
        snprintf(filename, FILENAME_MAX_LEN, "file_%d.txt", i);
        
        fp = fopen(filename, "r");
        if (fp == NULL) {
            fprintf(stderr, "Lỗi: Không thể mở file %s\n", filename);
            return -1;
        }
        
        printf("Đang xử lý file: %s ... ", filename);
        fflush(stdout);
        
        // Đọc tất cả các số trong file
        while (fscanf(fp, "%d", &number) == 1) {
            total_sum += number;
            if (number % 2 == 1) {
                odd_count++;
            }
            count_numbers++;
        }
        
        if (fclose(fp) != 0) {
            fprintf(stderr, "Lỗi: Không thể đóng file %s\n", filename);
            return -1;
        }
        
        printf("Hoàn tát\n");
    }
    
    printf("\n=== Kết quả Single Thread ===\n");
    printf("Tổng cộng: %d số\n", count_numbers);
    printf("Tổng của các số: %lld\n", total_sum);
    printf("Số lượng số lẻ: %d\n\n", odd_count);
    
    return total_sum;
}

int main(void) {
    clock_t start_time, end_time;
    double elapsed_time;
    
    start_time = clock();
    
    long long result = read_files_sequential();
    
    end_time = clock();
    elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    if (result == -1) {
        fprintf(stderr, "Đọc files thất bại\n");
        return EXIT_FAILURE;
    }
    
    printf("Thời gian thực thi: %.6f giây\n", elapsed_time);
    
    return EXIT_SUCCESS;
}
