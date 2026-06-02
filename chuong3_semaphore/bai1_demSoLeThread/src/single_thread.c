/*
 * =============================================================================
 * Bài toán 1: Đếm số lẻ từ 1 đến 100 tỷ - PHIÊN BẢN SINGLE-THREAD
 * =============================================================================
 * Mô tả: Sử dụng một luồng duy nhất để đếm số lẻ từ 1 đến 100,000,000,000
 * Dữ liệu: unsigned long long (để tránh tràn số)
 * Đo thời gian: milliseconds
 * =============================================================================
 */

#include <stdio.h>
#include <sys/time.h>
#include <string.h>

#define MAX_NUMBER 100000000000ULL  // 100 tỷ
#define PRINT_INTERVAL 10000000000ULL  // In tiến độ mỗi 10 tỷ

/*
 * Hàm đếm số lẻ - phiên bản Single-Thread
 * Tham số: không có
 * Trả về: Số lượng số lẻ từ 1 đến MAX_NUMBER
 */
unsigned long long count_odd_numbers() {
    unsigned long long count = 0;
    unsigned long long i;
    
    printf("Bắt đầu đếm số lẻ từ 1 đến %llu (Single-thread)...\n", MAX_NUMBER);
    
    for (i = 1; i <= MAX_NUMBER; i += 2) {
        count++;
        
        // In tiến độ mỗi 10 tỷ lần
        if (i % PRINT_INTERVAL == 1) {
            printf("  Đã xử lý đến: %llu | Số lẻ tìm thấy: %llu\n", i, count);
        }
    }
    
    return count;
}

/*
 * Hàm lấy thời gian hiện tại (milliseconds)
 */
long long get_time_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000LL) + (tv.tv_usec / 1000LL);
}

/*
 * Hàm main
 */
int main() {
    long long start_time, end_time;
    unsigned long long result;
    
    printf("========================================================\n");
    printf("  Bài toán: Đếm số lẻ từ 1 đến 100 tỷ (SINGLE-THREAD)\n");
    printf("========================================================\n\n");
    
    // Lấy thời gian bắt đầu
    start_time = get_time_ms();
    
    // Thực hiện đếm số lẻ
    result = count_odd_numbers();
    
    // Lấy thời gian kết thúc
    end_time = get_time_ms();
    
    // In kết quả
    printf("\n========================================================\n");
    printf("KẾT QUẢ:\n");
    printf("========================================================\n");
    printf("Tổng số lẻ từ 1 đến %llu: %llu\n", MAX_NUMBER, result);
    printf("Thời gian thực thi: %lld ms\n", end_time - start_time);
    printf("========================================================\n\n");
    
    return 0;
}
