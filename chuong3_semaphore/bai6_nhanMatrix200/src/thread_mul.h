#ifndef THREAD_MUL_H
#define THREAD_MUL_H

#include "matrix_utils.h"
#include <stddef.h>
#include <pthread.h>

/**
 * Struct chứa dữ liệu truyền cho mỗi thread
 * Mỗi thread sẽ tính toán một phần hàng của ma trận kết quả
 */
typedef struct {
    Matrix A;              // Ma trận A đầu vào
    Matrix B;              // Ma trận B đầu vào
    Matrix C;              // Ma trận C kết quả
    size_t A_rows;         // Số hàng của A
    size_t A_cols;         // Số cột của A (= số hàng của B)
    size_t B_cols;         // Số cột của B (cột của C)
    size_t start_row;      // Hàng bắt đầu tính toán
    size_t end_row;        // Hàng kết thúc tính toán (exclusive)
} ThreadData;

/**
 * Hàm worker cho thread - tính toán tích của các hàng được giao
 */
void* matrix_multiply_worker(void *arg);

/**
 * Nhân hai ma trận A x B = C sử dụng nhiều threads
 * num_threads: số lượng threads muốn dùng
 * Trả về 0 nếu thành công, -1 nếu lỗi
 */
int matrix_multiply_multithreaded(Matrix A, size_t A_rows, size_t A_cols,
                                   Matrix B, size_t B_cols,
                                   Matrix C, int num_threads);

#endif
