/*
 * Tệp: math_utils.c
 * Mô tả: Implementation của thư viện math_utils
 * Tuân thủ chuẩn C11, có kiểm tra NULL pointer và xử lý lỗi
 */

#include "math_utils.h"
#include <math.h>
#include <limits.h>

/*
 * Hàm: add
 * Cộng hai số thực với kiểm tra hợp lệ
 */
double add(double a, double b)
{
    /* Kiểm tra NaN và Inf */
    if (isnan(a) || isnan(b) || isinf(a) || isinf(b)) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ (NaN hoặc Inf)\n");
        return NAN;
    }
    
    return a + b;
}

/*
 * Hàm: subtract
 * Trừ hai số thực
 */
double subtract(double a, double b)
{
    /* Kiểm tra NaN và Inf */
    if (isnan(a) || isnan(b) || isinf(a) || isinf(b)) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ (NaN hoặc Inf)\n");
        return NAN;
    }
    
    return a - b;
}

/*
 * Hàm: multiply
 * Nhân hai số thực
 */
double multiply(double a, double b)
{
    /* Kiểm tra NaN và Inf */
    if (isnan(a) || isnan(b) || isinf(a) || isinf(b)) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ (NaN hoặc Inf)\n");
        return NAN;
    }
    
    return a * b;
}

/*
 * Hàm: divide
 * Chia hai số thực với kiểm tra chia cho 0
 */
double divide(double a, double b)
{
    /* Kiểm tra NaN và Inf */
    if (isnan(a) || isnan(b) || isinf(a) || isinf(b)) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ (NaN hoặc Inf)\n");
        return NAN;
    }
    
    /* Kiểm tra chia cho 0 */
    if (fabs(b) < EPSILON) {
        fprintf(stderr, "Lỗi: Chia cho 0\n");
        return NAN;
    }
    
    return a / b;
}

/*
 * Hàm: square
 * Tính bình phương của một số
 */
double square(double a)
{
    /* Kiểm tra NaN và Inf */
    if (isnan(a) || isinf(a)) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ (NaN hoặc Inf)\n");
        return NAN;
    }
    
    return a * a;
}

/*
 * Hàm: absolute
 * Tính giá trị tuyệt đối
 */
double absolute(double a)
{
    /* Kiểm tra NaN */
    if (isnan(a)) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ (NaN)\n");
        return NAN;
    }
    
    return fabs(a);
}

/*
 * Hàm: is_even
 * Kiểm tra số chẵn
 */
int is_even(int n)
{
    return (n % 2 == 0) ? 1 : 0;
}

/*
 * Hàm: factorial
 * Tính giai thừa với kiểm tra đầu vào hợp lệ
 */
long factorial(int n)
{
    /* Kiểm tra n >= 0 */
    if (n < 0) {
        fprintf(stderr, "Lỗi: Giai thừa không được định nghĩa cho số âm\n");
        return -1;
    }
    
    /* Trường hợp đặc biệt: 0! = 1 */
    if (n == 0 || n == 1) {
        return 1;
    }
    
    /* Tính giai thừa */
    long result = 1;
    for (int i = 2; i <= n; i++) {
        /* Kiểm tra tràn số */
        if (result > LLONG_MAX / i) {
            fprintf(stderr, "Lỗi: Tràn số khi tính giai thừa\n");
            return -1;
        }
        result *= i;
    }
    
    return result;
}
