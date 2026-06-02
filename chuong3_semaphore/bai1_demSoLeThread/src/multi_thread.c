/*
 * =============================================================================
 * Bài toán 1: Đếm số lẻ từ 1 đến 100 tỷ - PHIÊN BẢN MULTI-THREAD
 * =============================================================================
 * Mô tả: Sử dụng nhiều luồng để đếm số lẻ từ 1 đến 100,000,000,000
 *        Chia dải số cho các luồng xử lý song song
 * Dữ liệu: unsigned long long (để tránh tràn số)
 * Thư viện: pthread
 * Đo thời gian: milliseconds
 * =============================================================================
 */

#include <stdio.h>
#include <pthread.h>
#include <sys/time.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMBER 100000000000ULL  // 100 tỷ
#define NUM_THREADS 4               // Số lượng luồng
#define PRINT_INTERVAL 10000000000ULL  // In tiến độ mỗi 10 tỷ

/*
 * Cấu trúc dữ liệu để truyền thông tin cho mỗi luồng
 */
typedef struct {
    unsigned long long start;       // Số bắt đầu cho luồng này
    unsigned long long end;         // Số kết thúc cho luồng này
    unsigned long long count;       // Số lẻ tìm thấy (kết quả)
    int thread_id;                  // ID của luồng
} ThreadArgs;

/*
 * Hàm lấy thời gian hiện tại (milliseconds)
 */
long long get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000LL) + (tv.tv_usec / 1000LL);
}

/*
 * Hàm xử lý của luồng: Đếm số lẻ trong dải được gán
 * Tham số: con trỏ tới ThreadArgs
 * Trả về: con trỏ tới kết quả (không sử dụng)
 */
void* thread_count_odd(void* arg) {
    ThreadArgs* args = (ThreadArgs*)arg;
    unsigned long long i;
    unsigned long long count = 0;
    
    printf("  [Luồng %d] Bắt đầu từ %llu đến %llu\n", 
           args->thread_id, args->start, args->end);
    
    // Đếm số lẻ trong dải được gán
    // Nếu start là lẻ, bắt đầu từ start, nếu start là chẵn, bắt đầu từ start+1
    unsigned long long current = (args->start % 2 == 1) ? args->start : args->start + 1;
    
    for (i = current; i <= args->end; i += 2) {
        count++;
        
        // In tiến độ mỗi 10 tỷ lần
        if (i % PRINT_INTERVAL == 1 || (current == i)) {
            printf("  [Luồng %d] Đã xử lý đến: %llu | Số lẻ: %llu\n", 
                   args->thread_id, i, count);
        }
    }
    
    // Lưu kết quả vào cấu trúc
    args->count = count;
    
    printf("  [Luồng %d] Hoàn tất - Tổng số lẻ: %llu\n", args->thread_id, count);
    
    pthread_exit(NULL);
}

/*
 * Hàm main
 */
int main() {
    pthread_t threads[NUM_THREADS];
    ThreadArgs thread_args[NUM_THREADS];
    long long start_time, end_time;
    unsigned long long total_count = 0;
    unsigned long long range_per_thread;
    int i, ret;
    
    printf("========================================================\n");
    printf("  Bài toán: Đếm số lẻ từ 1 đến 100 tỷ (MULTI-THREAD)\n");
    printf("  Số luồng sử dụng: %d\n", NUM_THREADS);
    printf("========================================================\n\n");
    
    // Lấy thời gian bắt đầu
    start_time = get_time_ms();
    
    // Tính dải số cho mỗi luồng
    range_per_thread = MAX_NUMBER / NUM_THREADS;
    
    printf("Tạo %d luồng...\n", NUM_THREADS);
    printf("Dải số cho mỗi luồng: %llu\n\n", range_per_thread);
    
    // Tạo các luồng
    for (i = 0; i < NUM_THREADS; i++) {
        // Gán dải số cho luồng
        thread_args[i].start = i * range_per_thread + 1;
        
        // Luồng cuối cùng xử lý các số còn lại
        if (i == NUM_THREADS - 1) {
            thread_args[i].end = MAX_NUMBER;
        } else {
            thread_args[i].end = (i + 1) * range_per_thread;
        }
        
        thread_args[i].count = 0;
        thread_args[i].thread_id = i;
        
        // Tạo luồng
        ret = pthread_create(&threads[i], NULL, thread_count_odd, &thread_args[i]);
        
        // Kiểm tra lỗi khi tạo luồng
        if (ret != 0) {
            fprintf(stderr, "LỖI: Không thể tạo luồng %d. Mã lỗi: %d\n", i, ret);
            exit(EXIT_FAILURE);
        }
    }
    
    printf("Chờ tất cả luồng hoàn tất...\n\n");
    
    // Chờ tất cả luồng hoàn tát
    for (i = 0; i < NUM_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        
        // Kiểm tra lỗi khi join luồng
        if (ret != 0) {
            fprintf(stderr, "LỖI: Không thể join luồng %d. Mã lỗi: %d\n", i, ret);
            exit(EXIT_FAILURE);
        }
        
        // Cộng kết quả từ mỗi luồng
        total_count += thread_args[i].count;
    }
    
    // Lấy thời gian kết thúc
    end_time = get_time_ms();
    
    // In kết quả
    printf("\n========================================================\n");
    printf("KẾT QUẢ:\n");
    printf("========================================================\n");
    printf("Tổng số lẻ từ 1 đến %llu: %llu\n", MAX_NUMBER, total_count);
    printf("Thời gian thực thi: %lld ms\n", end_time - start_time);
    printf("========================================================\n\n");
    
    return 0;
}
