#include "thread_mul.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void* matrix_multiply_worker(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    
    // Tính toán C[i][j] = A[i][k] * B[k][j] cho từng hàng từ start_row đến end_row
    for (size_t i = data->start_row; i < data->end_row; i++) {
        for (size_t j = 0; j < data->B_cols; j++) {
            double sum = 0.0;
            for (size_t k = 0; k < data->A_cols; k++) {
                sum += data->A[i][k] * data->B[k][j];
            }
            data->C[i][j] = sum;
        }
    }
    
    pthread_exit(NULL);
}

int matrix_multiply_multithreaded(Matrix A, size_t A_rows, size_t A_cols,
                                   Matrix B, size_t B_cols,
                                   Matrix C, int num_threads) {
    if (A == NULL || B == NULL || C == NULL) {
        fprintf(stderr, "Error: One or more matrices are NULL\n");
        return -1;
    }
    
    if (num_threads <= 0) {
        fprintf(stderr, "Error: Invalid number of threads\n");
        return -1;
    }
    
    // Giới hạn số threads để không vượt quá số hàng
    if (num_threads > (int)A_rows) {
        num_threads = (int)A_rows;
    }
    
    pthread_t *threads = (pthread_t *)malloc(num_threads * sizeof(pthread_t));
    if (threads == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for thread array\n");
        return -1;
    }
    
    ThreadData *thread_args = (ThreadData *)malloc(num_threads * sizeof(ThreadData));
    if (thread_args == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for thread arguments\n");
        free(threads);
        return -1;
    }
    
    // Chia số hàng cho các threads
    size_t rows_per_thread = A_rows / num_threads;
    size_t remainder = A_rows % num_threads;
    
    size_t current_row = 0;
    for (int t = 0; t < num_threads; t++) {
        thread_args[t].A = A;
        thread_args[t].B = B;
        thread_args[t].C = C;
        thread_args[t].A_rows = A_rows;
        thread_args[t].A_cols = A_cols;
        thread_args[t].B_cols = B_cols;
        thread_args[t].start_row = current_row;
        
        // Phân phối thêm 1 hàng cho các thread đầu tiên nếu có dư
        size_t rows_for_this_thread = rows_per_thread + (t < (int)remainder ? 1 : 0);
        thread_args[t].end_row = current_row + rows_for_this_thread;
        
        current_row = thread_args[t].end_row;
        
        // Tạo thread
        if (pthread_create(&threads[t], NULL, matrix_multiply_worker, &thread_args[t]) != 0) {
            fprintf(stderr, "Error: Failed to create thread %d\n", t);
            
            // Dọn dẹp các threads đã tạo
            for (int i = 0; i < t; i++) {
                pthread_cancel(threads[i]);
            }
            free(threads);
            free(thread_args);
            return -1;
        }
    }
    
    // Chờ tất cả threads hoàn thành
    for (int t = 0; t < num_threads; t++) {
        if (pthread_join(threads[t], NULL) != 0) {
            fprintf(stderr, "Error: Failed to join thread %d\n", t);
            free(threads);
            free(thread_args);
            return -1;
        }
    }
    
    free(threads);
    free(thread_args);
    
    return 0;
}
