#include "matrix_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

Matrix allocate_matrix(size_t rows, size_t cols) {
    // Cấp phát mảng con trỏ cho các hàng
    Matrix m = (Matrix)malloc(rows * sizeof(double*));
    if (m == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for matrix rows\n");
        return NULL;
    }
    
    // Cấp phát bộ nhớ liên tục cho tất cả phần tử
    double *data = (double*)calloc(rows * cols, sizeof(double));
    if (data == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for matrix data\n");
        free(m);
        return NULL;
    }
    
    // Gán con trỏ đến từng hàng
    for (size_t i = 0; i < rows; i++) {
        m[i] = data + i * cols;
    }
    
    return m;
}

void free_matrix(Matrix m, size_t rows) {
    if (m == NULL) return;
    
    // Giải phóng bộ nhớ dữ liệu chính
    if (rows > 0 && m[0] != NULL) {
        free(m[0]);
    }
    
    // Giải phóng mảng con trỏ
    free(m);
}

void fill_random_matrix(Matrix m, size_t rows, size_t cols) {
    if (m == NULL) return;
    
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            // Sinh số thực ngẫu nhiên trong [0, 1)
            m[i][j] = (double)rand() / RAND_MAX;
        }
    }
}

void print_matrix(Matrix m, size_t rows, size_t cols) {
    if (m == NULL) return;
    
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            printf("%.4f ", m[i][j]);
        }
        printf("\n");
    }
}

int matrices_equal(Matrix m1, Matrix m2, size_t rows, size_t cols, double epsilon) {
    if (m1 == NULL || m2 == NULL) return 0;
    
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            double diff = fabs(m1[i][j] - m2[i][j]);
            if (diff > epsilon) {
                return 0;
            }
        }
    }
    return 1;
}
