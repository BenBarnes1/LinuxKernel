#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define NUM_FILES 10
#define FILENAME_MAX_LEN 20

/**
 * Cấu trúc để lưu trữ thông tin cần thiết cho mỗi luồng
 */
typedef struct {
    int file_id;
    long long sum;
    int odd_count;
    int total_numbers;
    int error;
} thread_data_t;

/**
 * Hàm xử lý cho mỗi luồng - đọc 1 file và tính tổng
 */
void* thread_process_file(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    FILE *fp;
    char filename[FILENAME_MAX_LEN];
    int number;
    
    // Kiểm tra NULL pointer
    if (data == NULL) {
        fprintf(stderr, "Lỗi: thread_data NULL\n");
        pthread_exit((void *)1);
    }
    
    snprintf(filename, FILENAME_MAX_LEN, "file_%d.txt", data->file_id);
    
    fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Luồng %d: Lỗi mở file %s - %s\n", 
                data->file_id, filename, strerror(errno));
        data->error = 1;
        pthread_exit((void *)1);
    }
    
    // Đọc và tính tổng
    data->sum = 0;
    data->odd_count = 0;
    data->total_numbers = 0;
    
    while (fscanf(fp, "%d", &number) == 1) {
        data->sum += number;
        if (number % 2 == 1) {
            data->odd_count++;
        }
        data->total_numbers++;
    }
    
    // Kiểm tra lỗi khi đọc
    if (ferror(fp)) {
        fprintf(stderr, "Luồng %d: Lỗi khi đọc file %s\n", data->file_id, filename);
        data->error = 1;
        fclose(fp);
        pthread_exit((void *)1);
    }
    
    if (fclose(fp) != 0) {
        fprintf(stderr, "Luồng %d: Lỗi đóng file %s\n", data->file_id, filename);
        data->error = 1;
        pthread_exit((void *)1);
    }
    
    data->error = 0;
    printf("Luồng %d: Hoàn tất xử lý file_%d.txt\n", data->file_id, data->file_id);
    pthread_exit((void *)0);
}

/**
 * Đọc song song 10 files sử dụng multithread
 */
long long read_files_multithreaded(void) {
    pthread_t threads[NUM_FILES];
    thread_data_t thread_data[NUM_FILES];
    int i, result;
    long long total_sum = 0;
    int total_odd_count = 0;
    int total_numbers = 0;
    void *thread_result;
    
    printf("=== Chế độ Multi Thread ===\n");
    printf("Đang tạo %d luồng để xử lý %d files...\n\n", NUM_FILES, NUM_FILES);
    
    // Tạo các luồng
    for (i = 0; i < NUM_FILES; i++) {
        thread_data[i].file_id = i + 1;
        thread_data[i].error = 0;
        
        result = pthread_create(&threads[i], NULL, thread_process_file, 
                               (void *)&thread_data[i]);
        
        if (result != 0) {
            fprintf(stderr, "Lỗi: Không thể tạo luồng %d - %s\n", 
                   i + 1, strerror(result));
            
            // Chờ các luồng đã tạo trước đó kết thúc
            for (int j = 0; j < i; j++) {
                pthread_join(threads[j], NULL);
            }
            return -1;
        }
        
        printf("Tạo luồng %d\n", i + 1);
    }
    
    printf("\nChờ tất cả luồng hoàn thành...\n\n");
    
    // Chờ tất cả các luồng kết thúc
    for (i = 0; i < NUM_FILES; i++) {
        result = pthread_join(threads[i], &thread_result);
        
        if (result != 0) {
            fprintf(stderr, "Lỗi: Không thể join luồng %d - %s\n", 
                   i + 1, strerror(result));
            return -1;
        }
        
        // Kiểm tra lỗi trong luồng
        if (thread_data[i].error != 0) {
            fprintf(stderr, "Lỗi: Luồng %d trả về lỗi\n", i + 1);
            return -1;
        }
        
        total_sum += thread_data[i].sum;
        total_odd_count += thread_data[i].odd_count;
        total_numbers += thread_data[i].total_numbers;
    }
    
    printf("\n=== Kết quả Multi Thread ===\n");
    printf("Tổng cộng: %d số\n", total_numbers);
    printf("Tổng của các số: %lld\n", total_sum);
    printf("Số lượng số lẻ: %d\n\n", total_odd_count);
    
    return total_sum;
}

int main(void) {
    clock_t start_time, end_time;
    double elapsed_time;
    
    start_time = clock();
    
    long long result = read_files_multithreaded();
    
    end_time = clock();
    elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    
    if (result == -1) {
        fprintf(stderr, "Đọc files thất bại\n");
        return EXIT_FAILURE;
    }
    
    printf("Thời gian thực thi: %.6f giây\n", elapsed_time);
    
    return EXIT_SUCCESS;
}
