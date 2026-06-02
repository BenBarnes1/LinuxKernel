/*
 * Tệp: main.c
 * Mô tả: Chương trình chính sử dụng thư viện math_utils (shared library)
 * Tuân thủ chuẩn C11
 */

#include "math_utils.h"
#include <stdlib.h>
#include <string.h>

/*
 * Hàm: display_menu
 * Hiển thị menu các lựa chọn
 */
void display_menu(void)
{
    printf("\n╔═══════════════════════════════════════════════════╗\n");
    printf("║           CHƯƠNG TRÌNH TÍNH TOÁN MATH            ║\n");
    printf("║      Sử dụng thư viện math_utils (Shared)        ║\n");
    printf("╠═══════════════════════════════════════════════════╣\n");
    printf("║  1. Cộng hai số                                  ║\n");
    printf("║  2. Trừ hai số                                   ║\n");
    printf("║  3. Nhân hai số                                  ║\n");
    printf("║  4. Chia hai số                                  ║\n");
    printf("║  5. Bình phương một số                           ║\n");
    printf("║  6. Giá trị tuyệt đối                            ║\n");
    printf("║  7. Kiểm tra số chẵn/lẻ                          ║\n");
    printf("║  8. Tính giai thừa                               ║\n");
    printf("║  0. Thoát                                        ║\n");
    printf("╚═══════════════════════════════════════════════════╝\n");
}

/*
 * Hàm: safe_read_double
 * Đọc an toàn một số thực từ người dùng
 * Trả về: số thực đã đọc hoặc 0.0 nếu lỗi
 */
double safe_read_double(const char *prompt)
{
    /* Kiểm tra con trỏ prompt */
    if (prompt == NULL) {
        fprintf(stderr, "Lỗi: prompt là NULL\n");
        return 0.0;
    }
    
    char buffer[256];
    printf("%s", prompt);
    
    /* Kiểm tra fgets không NULL */
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Lỗi: Không thể đọc đầu vào\n");
        return 0.0;
    }
    
    /* Chuyển đổi chuỗi thành số thực */
    char *endptr = NULL;
    double value = strtod(buffer, &endptr);
    
    /* Kiểm tra chuyển đổi thành công */
    if (endptr == buffer) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ\n");
        return 0.0;
    }
    
    return value;
}

/*
 * Hàm: safe_read_int
 * Đọc an toàn một số nguyên từ người dùng
 * Trả về: số nguyên đã đọc hoặc 0 nếu lỗi
 */
int safe_read_int(const char *prompt)
{
    /* Kiểm tra con trỏ prompt */
    if (prompt == NULL) {
        fprintf(stderr, "Lỗi: prompt là NULL\n");
        return 0;
    }
    
    char buffer[256];
    printf("%s", prompt);
    
    /* Kiểm tra fgets không NULL */
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        fprintf(stderr, "Lỗi: Không thể đọc đầu vào\n");
        return 0;
    }
    
    /* Chuyển đổi chuỗi thành số nguyên */
    char *endptr = NULL;
    long value = strtol(buffer, &endptr, 10);
    
    /* Kiểm tra chuyển đổi thành công */
    if (endptr == buffer) {
        fprintf(stderr, "Lỗi: Đầu vào không hợp lệ\n");
        return 0;
    }
    
    return (int)value;
}

/*
 * Hàm: perform_addition
 * Thực hiện phép cộng
 */
void perform_addition(void)
{
    printf("\n--- Phép Cộng ---\n");
    double a = safe_read_double("Nhập số thứ nhất: ");
    double b = safe_read_double("Nhập số thứ hai: ");
    double result = add(a, b);
    printf("Kết quả: %.2f + %.2f = %.2f\n", a, b, result);
}

/*
 * Hàm: perform_subtraction
 * Thực hiện phép trừ
 */
void perform_subtraction(void)
{
    printf("\n--- Phép Trừ ---\n");
    double a = safe_read_double("Nhập số bị trừ: ");
    double b = safe_read_double("Nhập số trừ: ");
    double result = subtract(a, b);
    printf("Kết quả: %.2f - %.2f = %.2f\n", a, b, result);
}

/*
 * Hàm: perform_multiplication
 * Thực hiện phép nhân
 */
void perform_multiplication(void)
{
    printf("\n--- Phép Nhân ---\n");
    double a = safe_read_double("Nhập số thứ nhất: ");
    double b = safe_read_double("Nhập số thứ hai: ");
    double result = multiply(a, b);
    printf("Kết quả: %.2f * %.2f = %.2f\n", a, b, result);
}

/*
 * Hàm: perform_division
 * Thực hiện phép chia
 */
void perform_division(void)
{
    printf("\n--- Phép Chia ---\n");
    double a = safe_read_double("Nhập số bị chia: ");
    double b = safe_read_double("Nhập số chia: ");
    double result = divide(a, b);
    
    if (isnan(result)) {
        printf("Kết quả: Lỗi (có thể do chia cho 0)\n");
    } else {
        printf("Kết quả: %.2f / %.2f = %.2f\n", a, b, result);
    }
}

/*
 * Hàm: perform_square
 * Thực hiện phép bình phương
 */
void perform_square(void)
{
    printf("\n--- Bình Phương ---\n");
    double a = safe_read_double("Nhập một số: ");
    double result = square(a);
    printf("Kết quả: (%.2f)^2 = %.2f\n", a, result);
}

/*
 * Hàm: perform_absolute
 * Tính giá trị tuyệt đối
 */
void perform_absolute(void)
{
    printf("\n--- Giá Trị Tuyệt Đối ---\n");
    double a = safe_read_double("Nhập một số: ");
    double result = absolute(a);
    printf("Kết quả: |%.2f| = %.2f\n", a, result);
}

/*
 * Hàm: check_even_odd
 * Kiểm tra số chẵn/lẻ
 */
void check_even_odd(void)
{
    printf("\n--- Kiểm Tra Chẵn/Lẻ ---\n");
    int n = safe_read_int("Nhập một số nguyên: ");
    int result = is_even(n);
    
    if (result == 1) {
        printf("%d là số chẵn\n", n);
    } else {
        printf("%d là số lẻ\n", n);
    }
}

/*
 * Hàm: calculate_factorial
 * Tính giai thừa
 */
void calculate_factorial(void)
{
    printf("\n--- Giai Thừa ---\n");
    int n = safe_read_int("Nhập một số nguyên (>= 0): ");
    long result = factorial(n);
    
    if (result == -1) {
        printf("Lỗi: Không thể tính giai thừa\n");
    } else {
        printf("Kết quả: %d! = %ld\n", n, result);
    }
}

/*
 * Hàm: main
 * Hàm chính
 */
int main(void)
{
    int choice;
    
    printf("\n╔═════════════════════════════════════════════════════╗\n");
    printf("║  Chào mừng đến với chương trình tính toán Math     ║\n");
    printf("║  Sử dụng shared library math_utils                 ║\n");
    printf("╚═════════════════════════════════════════════════════╝\n");
    
    /* Vòng lặp chính */
    do {
        display_menu();
        choice = safe_read_int("Nhập lựa chọn của bạn (0-8): ");
        
        switch (choice) {
            case 1:
                perform_addition();
                break;
            case 2:
                perform_subtraction();
                break;
            case 3:
                perform_multiplication();
                break;
            case 4:
                perform_division();
                break;
            case 5:
                perform_square();
                break;
            case 6:
                perform_absolute();
                break;
            case 7:
                check_even_odd();
                break;
            case 8:
                calculate_factorial();
                break;
            case 0:
                printf("\nCảm ơn bạn đã sử dụng chương trình. Tạm biệt!\n");
                printf("═════════════════════════════════════════════════════\n\n");
                return EXIT_SUCCESS;
            default:
                printf("Lỗi: Lựa chọn không hợp lệ. Vui lòng nhập 0-8.\n");
        }
    } while (1);
    
    return EXIT_SUCCESS;
}
