/*
 ============================================================================
 Tên chương trình: Mutex với Biến dùng chung (Shared Variable)
 
 Mô tả:
 - Tạo một biến toàn cục ban đầu bằng 0
 - Tạo 2 thread, mỗi thread tăng biến lên 1 (lặp 1 triệu lần)
 - Sử dụng pthread_mutex_t để bảo vệ biến khỏi Race Condition
 - In ra kết quả cuối cùng của biến
 - Kiểm tra lỗi khi tạo thread và khởi tạo mutex
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// ============================================================================
// HẰNG SỐ VÀ BIẾN TOÀN CỤC
// ============================================================================

#define NUM_ITERATIONS 1000000  // Số lần mỗi thread tăng biến (1 triệu)
#define NUM_THREADS 2           // Số thread

// Biến toàn cục - dùng chung giữa các thread
int shared_counter = 0;

// Mutex - Đối tượng khóa để bảo vệ biến toàn cục
pthread_mutex_t counter_mutex;

// ============================================================================
// HÀM WRAPPER - HÀM AN TOÀN LOCK/UNLOCK MUTEX
// ============================================================================

/*
 * Hàm: safe_mutex_lock()
 * Mô tả: Khóa mutex một cách an toàn với kiểm tra lỗi
 * Tham số: mutex - con trỏ đến mutex cần khóa
 * Trả về: 0 nếu thành công, -1 nếu lỗi
*/
int safe_mutex_lock(pthread_mutex_t *mutex) {
    int ret = pthread_mutex_lock(mutex);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Không thể khóa mutex: %d\n", ret);
        return -1;
    }
    return 0;
}

/*
 * Hàm: safe_mutex_unlock()
 * Mô tả: Mở khóa mutex một cách an toàn với kiểm tra lỗi
 * Tham số: mutex - con trỏ đến mutex cần mở khóa
 * Trả về: 0 nếu thành công, -1 nếu lỗi
*/
int safe_mutex_unlock(pthread_mutex_t *mutex) {
    int ret = pthread_mutex_unlock(mutex);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Không thể mở khóa mutex: %d\n", ret);
        return -1;
    }
    return 0;
}

// ============================================================================
// HÀM THI THỐ (THREAD FUNCTION)
// ============================================================================

/*
 * Hàm: thread_increment_counter()
 * Mô tả: Hàm được gọi bởi mỗi thread để tăng counter
 * Tham số: arg - con trỏ tham số (thread id)
 * Trả về: NULL
 * 
 * Chi tiết:
 * 1. Lặp NUM_ITERATIONS lần
 * 2. Mỗi lần lặp:
 *    a) Khóa mutex để truy cập counter
 *    b) Tăng counter lên 1
 *    c) Mở khóa mutex để các thread khác có thể truy cập
 *    d) Tiếp tục lặp
*/
void* thread_increment_counter(void *arg) {
    long thread_id = (long)arg;
    
    printf("[Thread %ld] Bắt đầu tăng counter %d lần...\n", 
           thread_id, NUM_ITERATIONS);
    
    // Vòng lặp NUM_ITERATIONS lần
    for (int i = 0; i < NUM_ITERATIONS; i++) {
        
        // BƯỚC 1: Khóa mutex - chỉ 1 thread được phép vào phần này tại 1 thời điểm
        if (safe_mutex_lock(&counter_mutex) < 0) {
            fprintf(stderr, "[Thread %ld] Lỗi khi khóa mutex\n", thread_id);
            return NULL;
        }
        
        // BƯỚC 2: Vùng tới hạn (Critical Section) - an toàn, không race condition
        // Chỉ 1 thread được phép chạy code này tại 1 thời điểm
        shared_counter++;
        
        // BƯỚC 3: Mở khóa mutex - cho phép thread khác vào
        if (safe_mutex_unlock(&counter_mutex) < 0) {
            fprintf(stderr, "[Thread %ld] Lỗi khi mở khóa mutex\n", thread_id);
            return NULL;
        }
        
        // Hiển thị tiến độ (mỗi 100000 lần lặp)
        if ((i + 1) % 100000 == 0) {
            printf("[Thread %ld] Hoàn thành %d lần lặp\n", thread_id, i + 1);
        }
    }
    
    printf("[Thread %ld] Hoàn thành xong!\n", thread_id);
    return NULL;
}

// ============================================================================
// HÀM MAIN
// ============================================================================

int main() {
    pthread_t threads[NUM_THREADS];  // Mảng lưu thread IDs
    int ret;
    
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║ Chương trình: Mutex với Biến dùng chung (Shared Variable) ║\n");
    printf("║ Số thread: %d                                              ║\n", NUM_THREADS);
    printf("║ Mỗi thread tăng counter: %d lần                        ║\n", NUM_ITERATIONS);
    printf("╚══════════════════════════════════════════════════════════╝\n\n");
    
    // ========================================================================
    // BƯỚC 1: Khởi tạo mutex
    // ========================================================================
    printf("[MAIN] Khởi tạo mutex...\n");
    ret = pthread_mutex_init(&counter_mutex, NULL);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Không thể khởi tạo mutex: %d\n", ret);
        exit(EXIT_FAILURE);
    }
    printf("[MAIN] Mutex khởi tạo thành công\n\n");
    
    // ========================================================================
    // BƯỚC 2: Tạo các thread
    // ========================================================================
    printf("[MAIN] Tạo %d thread...\n", NUM_THREADS);
    for (long i = 0; i < NUM_THREADS; i++) {
        ret = pthread_create(&threads[i], NULL, thread_increment_counter, (void *)i);
        if (ret != 0) {
            fprintf(stderr, "[LỖI] Không thể tạo thread %ld: %d\n", i, ret);
            exit(EXIT_FAILURE);
        }
        printf("[MAIN] Tạo thread %ld thành công\n", i);
    }
    printf("\n");
    
    // ========================================================================
    // BƯỚC 3: Chờ các thread hoàn thành
    // ========================================================================
    printf("[MAIN] Chờ các thread hoàn thành...\n\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret != 0) {
            fprintf(stderr, "[LỖI] Không thể join thread %d: %d\n", i, ret);
            exit(EXIT_FAILURE);
        }
        printf("[MAIN] Thread %d đã hoàn thành\n", i);
    }
    printf("\n");
    
    // ========================================================================
    // BƯỚC 4: In kết quả và kiểm tra
    // ========================================================================
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║                     KẾT QUẢ                             ║\n");
    printf("╚══════════════════════════════════════════════════════════╝\n\n");
    
    int expected_value = NUM_THREADS * NUM_ITERATIONS;
    printf("Giá trị counter hiện tại: %d\n", shared_counter);
    printf("Giá trị kỳ vọng:          %d\n", expected_value);
    
    if (shared_counter == expected_value) {
        printf("\n✓ [PASS] Counter có giá trị CHÍNH XÁC\n");
    } else {
        printf("\n✗ [FAIL] Counter có giá trị SAI!\n");
        printf("  Chênh lệch: %d (không phải %d)\n", 
               shared_counter, expected_value);
    }
    printf("\n");
    
    // ========================================================================
    // BƯỚC 5: Giải phóng mutex
    // ========================================================================
    printf("[MAIN] Giải phóng mutex...\n");
    ret = pthread_mutex_destroy(&counter_mutex);
    if (ret != 0) {
        fprintf(stderr, "[LỖI] Không thể giải phóng mutex: %d\n", ret);
        exit(EXIT_FAILURE);
    }
    printf("[MAIN] Mutex đã được giải phóng\n\n");
    
    printf("[MAIN] Chương trình hoàn thành thành công!\n");
    
    return EXIT_SUCCESS;
}
