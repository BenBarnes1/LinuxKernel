/*
 ============================================================================
 Tên chương trình: Unit Test cho Mutex với Biến dùng chung
 
 Mô tả:
 - Kiểm tra liệu biến cuối cùng có đúng bằng tổng số lần lặp của 2 thread
 - Test với các số lần lặp khác nhau
 - Test race condition (nếu không dùng mutex)
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <assert.h>
#include <string.h>

// ============================================================================
// HẰNG SỐ VÀ BIẾN TOÀN CỤC
// ============================================================================

#define NUM_THREADS 2

// ============================================================================
// TEST 1: Mutex được sử dụng đúng cách (AN TOÀN)
// ============================================================================

int shared_counter_safe = 0;
pthread_mutex_t mutex_safe;

// ============================================================================
// TEST 2: Mutex không được sử dụng (KHÔNG AN TOÀN - Race Condition)
// ============================================================================

int shared_counter_unsafe = 0;

void* thread_unsafe_increment(void *arg) {
    // Không dùng mutex - có thể xảy ra race condition
    for (int i = 0; i < 10000; i++) {
        shared_counter_unsafe++;  // Hoạt động không an toàn
    }
    return NULL;
}

// ============================================================================
// TEST STRUCTURE - KIỂM TRA AN TOÀN HƠN
// ============================================================================

typedef struct {
    int counter;
    int iterations;
    pthread_mutex_t mutex;
} ThreadTestData;

void* thread_with_data(void *arg) {
    ThreadTestData *data = (ThreadTestData *)arg;
    
    for (int i = 0; i < data->iterations; i++) {
        pthread_mutex_lock(&data->mutex);
        data->counter++;
        pthread_mutex_unlock(&data->mutex);
    }
    return NULL;
}

// ============================================================================
// HÀM TEST CHÍNH
// ============================================================================

void run_test_suite(void) {
    printf("\n╔════════════════════════════════════════════════════╗\n");
    printf("║          UNIT TEST - MUTEX SYNCHRONIZATION          ║\n");
    printf("╚════════════════════════════════════════════════════╝\n\n");
    
    int tests_passed = 0;
    int tests_total = 0;
    
    // ========================================================================
    // TEST 1: Kiểm tra với 10,000 lần lặp
    // ========================================================================
    printf("[TEST 1] Mutex với 10,000 lần lặp\n");
    printf("─────────────────────────────────────────────────────\n");
    {
        tests_total++;
        ThreadTestData data;
        data.counter = 0;
        data.iterations = 10000;
        pthread_mutex_init(&data.mutex, NULL);
        
        pthread_t threads[NUM_THREADS];
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_create(&threads[i], NULL, thread_with_data, &data);
        }
        
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
        
        int expected = NUM_THREADS * 10000;
        if (data.counter == expected) {
            printf("  ✓ [PASS] Counter = %d (chính xác)\n", data.counter);
            tests_passed++;
        } else {
            printf("  ✗ [FAIL] Counter = %d (kỳ vọng: %d)\n", 
                   data.counter, expected);
        }
        
        pthread_mutex_destroy(&data.mutex);
    }
    printf("\n");
    
    // ========================================================================
    // TEST 2: Kiểm tra với 100,000 lần lặp
    // ========================================================================
    printf("[TEST 2] Mutex với 100,000 lần lặp\n");
    printf("─────────────────────────────────────────────────────\n");
    {
        tests_total++;
        ThreadTestData data;
        data.counter = 0;
        data.iterations = 100000;
        pthread_mutex_init(&data.mutex, NULL);
        
        pthread_t threads[NUM_THREADS];
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_create(&threads[i], NULL, thread_with_data, &data);
        }
        
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
        
        int expected = NUM_THREADS * 100000;
        if (data.counter == expected) {
            printf("  ✓ [PASS] Counter = %d (chính xác)\n", data.counter);
            tests_passed++;
        } else {
            printf("  ✗ [FAIL] Counter = %d (kỳ vọng: %d)\n", 
                   data.counter, expected);
        }
        
        pthread_mutex_destroy(&data.mutex);
    }
    printf("\n");
    
    // ========================================================================
    // TEST 3: Kiểm tra với 1,000,000 lần lặp (như bài chính)
    // ========================================================================
    printf("[TEST 3] Mutex với 1,000,000 lần lặp\n");
    printf("─────────────────────────────────────────────────────\n");
    {
        tests_total++;
        ThreadTestData data;
        data.counter = 0;
        data.iterations = 1000000;
        pthread_mutex_init(&data.mutex, NULL);
        
        pthread_t threads[NUM_THREADS];
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_create(&threads[i], NULL, thread_with_data, &data);
        }
        
        for (int i = 0; i < NUM_THREADS; i++) {
            pthread_join(threads[i], NULL);
        }
        
        int expected = NUM_THREADS * 1000000;
        if (data.counter == expected) {
            printf("  ✓ [PASS] Counter = %d (chính xác)\n", data.counter);
            tests_passed++;
        } else {
            printf("  ✗ [FAIL] Counter = %d (kỳ vọng: %d)\n", 
                   data.counter, expected);
        }
        
        pthread_mutex_destroy(&data.mutex);
    }
    printf("\n");
    
    // ========================================================================
    // TEST 4: Kiểm tra Race Condition (không dùng Mutex)
    // ========================================================================
    printf("[TEST 4] Kiểm tra Race Condition (không dùng Mutex)\n");
    printf("─────────────────────────────────────────────────────\n");
    {
        tests_total++;
        printf("  Chú ý: Test này có thể không lúc nào đều fail\n");
        printf("         (vì race condition không lúc nào đều xảy ra)\n\n");
        
        int races_detected = 0;
        int attempts = 5;
        
        // Chạy 5 lần để tăng khả năng phát hiện race condition
        for (int attempt = 0; attempt < attempts; attempt++) {
            shared_counter_unsafe = 0;
            pthread_t threads[NUM_THREADS];
            
            for (int i = 0; i < NUM_THREADS; i++) {
                pthread_create(&threads[i], NULL, 
                             thread_unsafe_increment, NULL);
            }
            
            for (int i = 0; i < NUM_THREADS; i++) {
                pthread_join(threads[i], NULL);
            }
            
            int expected = NUM_THREADS * 10000;
            if (shared_counter_unsafe != expected) {
                races_detected++;
                printf("  Lần %d: Race condition phát hiện! "
                       "Counter = %d (kỳ vọng: %d)\n",
                       attempt + 1, shared_counter_unsafe, expected);
            }
        }
        
        if (races_detected > 0) {
            printf("  ✓ [INFO] Race condition phát hiện %d/%d lần\n", 
                   races_detected, attempts);
        } else {
            printf("  ⚠ [INFO] Race condition không phát hiện "
                   "(may mắn hoặc hệ thống quá mạnh)\n");
        }
    }
    printf("\n");
    
    // ========================================================================
    // KẾT QUẢ TỔNG HỢP
    // ========================================================================
    printf("╔════════════════════════════════════════════════════╗\n");
    printf("║             KẾT QUẢ TỔNG HỢP TEST                ║\n");
    printf("╚════════════════════════════════════════════════════╝\n\n");
    printf("Tổng số test: %d\n", tests_total);
    printf("Test thành công: %d\n", tests_passed);
    printf("Test thất bại: %d\n", tests_total - tests_passed);
    printf("\nTỷ lệ: %.1f%%\n\n", 
           (tests_passed * 100.0) / tests_total);
    
    if (tests_passed == tests_total) {
        printf("✓ [PASS] TẤT CẢ TEST PASSED!\n\n");
    } else {
        printf("✗ [FAIL] CÓ TEST KHÔNG PASSED!\n\n");
    }
}

// ============================================================================
// HÀM MAIN
// ============================================================================

int main(int argc, char *argv[]) {
    printf("\n");
    printf("█████████████████████████████████████████████████████\n");
    printf("██ UNIT TEST - MUTEX SHARED VARIABLE SYNCHRONIZATION ██\n");
    printf("█████████████████████████████████████████████████████\n");
    
    run_test_suite();
    
    printf("Chương trình test hoàn thành!\n\n");
    
    return EXIT_SUCCESS;
}
