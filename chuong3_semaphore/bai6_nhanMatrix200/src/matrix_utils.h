#ifndef MATRIX_UTILS_H
#define MATRIX_UTILS_H

#include <stddef.h>

typedef double** Matrix;

/**
 * Cấp phát ma trận rows x cols trên heap
 * Trả về con trỏ NULL nếu lỗi
 */
Matrix allocate_matrix(size_t rows, size_t cols);

/**
 * Giải phóng bộ nhớ ma trận
 */
void free_matrix(Matrix m, size_t rows);

/**
 * Sinh ma trận ngẫu nhiên với giá trị trong [0, 1)
 */
void fill_random_matrix(Matrix m, size_t rows, size_t cols);

/**
 * In ra ma trận (chỉ dùng cho test, ma trận nhỏ)
 */
void print_matrix(Matrix m, size_t rows, size_t cols);

/**
 * So sánh hai ma trận với sai số cho phép epsilon
 * Trả về 1 nếu bằng, 0 nếu khác
 */
int matrices_equal(Matrix m1, Matrix m2, size_t rows, size_t cols, double epsilon);

#endif
