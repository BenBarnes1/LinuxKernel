#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "matrix_utils.h"
#include "thread_mul.h"

#define MATRIX_SIZE 200
#define NUM_MATRICES 10
#define NUM_THREADS 5

int main(void) {
    srand((unsigned int)time(NULL));
    
    printf("Matrix Chain Multiplication with Multithreading\n");
    printf("Matrix size: %dx%d, Number of matrices: %d, Threads: %d\n\n",
           MATRIX_SIZE, MATRIX_SIZE, NUM_MATRICES, NUM_THREADS);
    
    // Cấp phát 10 ma trận đầu vào
    Matrix matrices[NUM_MATRICES];
    for (int i = 0; i < NUM_MATRICES; i++) {
        matrices[i] = allocate_matrix(MATRIX_SIZE, MATRIX_SIZE);
        if (matrices[i] == NULL) {
            fprintf(stderr, "Error: Failed to allocate matrix %d\n", i);
            
            // Dọn dẹp các ma trận đã cấp phát
            for (int j = 0; j < i; j++) {
                free_matrix(matrices[j], MATRIX_SIZE);
            }
            return 1;
        }
        
        // Sinh dữ liệu ngẫu nhiên
        fill_random_matrix(matrices[i], MATRIX_SIZE, MATRIX_SIZE);
        printf("Matrix M%d allocated and filled with random data\n", i + 1);
    }
    
    printf("\nStarting matrix chain multiplication...\n");
    
    // Cấp phát ma trận kết quả tạm thời
    Matrix result = allocate_matrix(MATRIX_SIZE, MATRIX_SIZE);
    if (result == NULL) {
        fprintf(stderr, "Error: Failed to allocate result matrix\n");
        for (int i = 0; i < NUM_MATRICES; i++) {
            free_matrix(matrices[i], MATRIX_SIZE);
        }
        return 1;
    }
    
    // Nhân chuỗi: R1 = M1 x M2, R2 = R1 x M3, ..., R9 = R8 x M10
    clock_t start = clock();
    
    // Phép nhân đầu tiên: M1 x M2 = result
    printf("\nStep 1: M1 x M2...\n");
    if (matrix_multiply_multithreaded(matrices[0], MATRIX_SIZE, MATRIX_SIZE,
                                       matrices[1], MATRIX_SIZE,
                                       result, NUM_THREADS) != 0) {
        fprintf(stderr, "Error: Matrix multiplication failed at step 1\n");
        goto cleanup;
    }
    printf("Step 1 completed\n");
    
    // Các phép nhân tiếp theo: result x M[i] = result
    for (int i = 2; i < NUM_MATRICES; i++) {
        printf("\nStep %d: Result x M%d...\n", i, i + 1);
        if (matrix_multiply_multithreaded(result, MATRIX_SIZE, MATRIX_SIZE,
                                           matrices[i], MATRIX_SIZE,
                                           result, NUM_THREADS) != 0) {
            fprintf(stderr, "Error: Matrix multiplication failed at step %d\n", i);
            goto cleanup;
        }
        printf("Step %d completed\n", i);
    }
    
    clock_t end = clock();
    double elapsed_time = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("\n=== Computation Complete ===\n");
    printf("Total execution time: %.4f seconds\n", elapsed_time);
    
    // In một phần nhỏ của kết quả cuối cùng (5x5 góc trên trái)
    printf("\nFinal result matrix (first 5x5 block):\n");
    for (int i = 0; i < 5 && i < MATRIX_SIZE; i++) {
        for (int j = 0; j < 5 && j < MATRIX_SIZE; j++) {
            printf("%.6e ", result[i][j]);
        }
        printf("\n");
    }
    
cleanup:
    // Dọn dẹp bộ nhớ
    for (int i = 0; i < NUM_MATRICES; i++) {
        free_matrix(matrices[i], MATRIX_SIZE);
    }
    free_matrix(result, MATRIX_SIZE);
    
    printf("\nMemory cleaned up successfully\n");
    
    return 0;
}
