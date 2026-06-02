/*
 * Tệp: math_utils.h
 * Mô tả: Header file cho thư viện math_utils
 * Cung cấp các hàm tính toán toán học cơ bản
 * Tuân thủ chuẩn C11
 */

#ifndef MATH_UTILS_H
#define MATH_UTILS_H

#include <stdio.h>

/* Định nghĩa các hằng số */
#define MAX_ITERATIONS 100
#define EPSILON 1e-10

/*
 * Hàm: add
 * Tham số:
 *   - a: số thứ nhất (double)
 *   - b: số thứ hai (double)
 * Trả về: tổng của a và b
 * Mô tả: Cộng hai số thực
 */
double add(double a, double b);

/*
 * Hàm: subtract
 * Tham số:
 *   - a: số bị trừ (double)
 *   - b: số trừ (double)
 * Trả về: hiệu của a - b
 * Mô tả: Trừ hai số thực
 */
double subtract(double a, double b);

/*
 * Hàm: multiply
 * Tham số:
 *   - a: thừa số thứ nhất (double)
 *   - b: thừa số thứ hai (double)
 * Trả về: tích của a * b
 * Mô tả: Nhân hai số thực
 */
double multiply(double a, double b);

/*
 * Hàm: divide
 * Tham số:
 *   - a: số bị chia (double)
 *   - b: số chia (double)
 * Trả về: thương của a / b, hoặc NaN nếu b == 0
 * Mô tả: Chia hai số thực với kiểm tra chia cho 0
 */
double divide(double a, double b);

/*
 * Hàm: square
 * Tham số:
 *   - a: số cần bình phương (double)
 * Trả về: a^2
 * Mô tả: Tính bình phương của một số
 */
double square(double a);

/*
 * Hàm: absolute
 * Tham số:
 *   - a: số cần lấy giá trị tuyệt đối (double)
 * Trả về: |a|
 * Mô tả: Tính giá trị tuyệt đối
 */
double absolute(double a);

/*
 * Hàm: is_even
 * Tham số:
 *   - n: số nguyên cần kiểm tra (int)
 * Trả về: 1 nếu n là số chẵn, 0 nếu n là số lẻ
 * Mô tả: Kiểm tra một số có phải là chẵn không
 */
int is_even(int n);

/*
 * Hàm: factorial
 * Tham số:
 *   - n: số nguyên (int)
 * Trả về: n!, hoặc -1 nếu n < 0
 * Mô tả: Tính giai thừa của n với kiểm tra hợp lệ
 */
long factorial(int n);

#endif /* MATH_UTILS_H */
