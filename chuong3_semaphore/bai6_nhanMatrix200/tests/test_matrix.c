#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "../src/matrix_utils.h"
#include "../src/thread_mul.h"

/**
 * Test đơn giản: Nhân hai ma trận 3x3
 * A = [[1, 2, 3],     B = [[4, 5, 6],     C = A * B = [[30, 36, 42],
 *      [4, 5, 6],          [7, 8, 9],                   [66, 81, 96],
 *      [7, 8, 9]]          [10, 11, 12]]                [102, 126, 150]]
 */
int test_simple_3x3_matrix(void) {
    printf("=== Test: 3x3 Matrix Multiplication ===\n");
    
    // Cấp phát các ma trận
    Matrix A = allocate_matrix(3, 3);
    Matrix B = allocate_matrix(3, 3);
    Matrix C = allocate_matrix(3, 3);
    Matrix C_expected = allocate_matrix(3, 3);
    
    if (A == NULL || B == NULL || C == NULL || C_expected == NULL) {
        fprintf(stderr, "Error: Failed to allocate matrices\n");
        return 0;
    }
    
    // Khởi tạo ma trận A
    A[0][0] = 1.0; A[0][1] = 2.0; A[0][2] = 3.0;
    A[1][0] = 4.0; A[1][1] = 5.0; A[1][2] = 6.0;
    A[2][0] = 7.0; A[2][1] = 8.0; A[2][2] = 9.0;
    
    // Khởi tạo ma trận B
    B[0][0] = 4.0; B[0][1] = 5.0; B[0][2] = 6.0;
    B[1][0] = 7.0; B[1][1] = 8.0; B[1][2] = 9.0;
    B[2][0] = 10.0; B[2][1] = 11.0; B[2][2] = 12.0;
    
    // Kết quả kỳ vọng: C = A * B
    C_expected[0][0] = 30.0;  C_expected[0][1] = 36.0;  C_expected[0][2] = 42.0;
    C_expected[1][0] = 66.0;  C_expected[1][1] = 81.0;  C_expected[1][2] = 96.0;
    C_expected[2][0] = 102.0; C_expected[2][1] = 126.0; C_expected[2][2] = 150.0;
    
    printf("Matrix A:\n");
    print_matrix(A, 3, 3);
    
    printf("\nMatrix B:\n");
    print_matrix(B, 3, 3);
    
    // Thực hiện phép nhân với 2 threads
    printf("\nPerforming multithreaded multiplication (2 threads)...\n");
    int result = matrix_multiply_multithreaded(A, 3, 3, B, 3, C, 2);
    
    if (result != 0) {
        fprintf(stderr, "Error: Matrix multiplication failed\n");
        free_matrix(A, 3);
        free_matrix(B, 3);
        free_matrix(C, 3);
        free_matrix(C_expected, 3);
        return 0;
    }
    
    printf("\nResult Matrix C (A x B):\n");
    print_matrix(C, 3, 3);
    
    printf("\nExpected Matrix C:\n");
    print_matrix(C_expected, 3, 3);
    
    // So sánh kết quả
    if (matrices_equal(C, C_expected, 3, 3, 1e-9)) {
        printf("\n✓ TEST PASSED: Matrix multiplication result is correct!\n");
        free_matrix(A, 3);
        free_matrix(B, 3);
        free_matrix(C, 3);
        free_matrix(C_expected, 3);
        return 1;
    } else {
        printf("\n✗ TEST FAILED: Matrix multiplication result is incorrect!\n");
        printf("\nDifferences:\n");
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                printf("C[%d][%d]: got %.2f, expected %.2f (diff: %.2f)\n",
                       i, j, C[i][j], C_expected[i][j], C[i][j] - C_expected[i][j]);
            }
        }
        free_matrix(A, 3);
        free_matrix(B, 3);
        free_matrix(C, 3);
        free_matrix(C_expected, 3);
        return 0;
    }
}

/**
 * Test: Nhân ma trận với 1 thread
 */
int test_single_thread(void) {
    printf("\n=== Test: Single Thread ===\n");
    
    Matrix A = allocate_matrix(2, 2);
    Matrix B = allocate_matrix(2, 2);
    Matrix C = allocate_matrix(2, 2);
    Matrix C_expected = allocate_matrix(2, 2);
    
    if (A == NULL || B == NULL || C == NULL || C_expected == NULL) {
        fprintf(stderr, "Error: Failed to allocate matrices\n");
        return 0;
    }
    
    // A = [[1, 2], [3, 4]]
    // B = [[5, 6], [7, 8]]
    // C = [[19, 22], [43, 50]]
    
    A[0][0] = 1.0; A[0][1] = 2.0;
    A[1][0] = 3.0; A[1][1] = 4.0;
    
    B[0][0] = 5.0; B[0][1] = 6.0;
    B[1][0] = 7.0; B[1][1] = 8.0;
    
    C_expected[0][0] = 19.0; C_expected[0][1] = 22.0;
    C_expected[1][0] = 43.0; C_expected[1][1] = 50.0;
    
    int result = matrix_multiply_multithreaded(A, 2, 2, B, 2, C, 1);
    
    if (result != 0) {
        fprintf(stderr, "Error: Single thread multiplication failed\n");
        free_matrix(A, 2);
        free_matrix(B, 2);
        free_matrix(C, 2);
        free_matrix(C_expected, 2);
        return 0;
    }
    
    if (matrices_equal(C, C_expected, 2, 2, 1e-9)) {
        printf("✓ TEST PASSED: Single thread multiplication is correct!\n");
        free_matrix(A, 2);
        free_matrix(B, 2);
        free_matrix(C, 2);
        free_matrix(C_expected, 2);
        return 1;
    } else {
        printf("✗ TEST FAILED: Single thread multiplication is incorrect!\n");
        free_matrix(A, 2);
        free_matrix(B, 2);
        free_matrix(C, 2);
        free_matrix(C_expected, 2);
        return 0;
    }
}

int main(void) {
    printf("Running Matrix Multiplication Unit Tests\n");
    printf("=========================================\n\n");
    
    int passed = 0;
    int total = 2;
    
    if (test_simple_3x3_matrix()) {
        passed++;
    }
    
    if (test_single_thread()) {
        passed++;
    }
    
    printf("\n=========================================\n");
    printf("Tests passed: %d/%d\n", passed, total);
    
    if (passed == total) {
        printf("All tests passed!\n");
        return 0;
    } else {
        printf("Some tests failed!\n");
        return 1;
    }
}
