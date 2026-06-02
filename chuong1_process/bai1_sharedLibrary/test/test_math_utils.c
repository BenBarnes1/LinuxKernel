/*
 * Tệp: test_math_utils.c
 * Mô tả: Unit test cho thư viện math_utils
 * Sử dụng printf để báo cáo kết quả test
 */

#include "../include/math_utils.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Biến toàn cục để đếm số test thành công/thất bại */
static int tests_passed = 0;
static int tests_failed = 0;

/*
 * Macro: ASSERT_EQUAL
 * So sánh hai giá trị double với dung sai EPSILON
 */
#define ASSERT_EQUAL(expected, actual, tolerance) \
    do { \
        if (fabs((expected) - (actual)) < (tolerance)) { \
            tests_passed++; \
        } else { \
            tests_failed++; \
            fprintf(stderr, "THẤT BẠI: Kỳ vọng %f, nhận %f\n", (expected), (actual)); \
        } \
    } while(0)

/*
 * Macro: ASSERT_INT_EQUAL
 * So sánh hai giá trị int
 */
#define ASSERT_INT_EQUAL(expected, actual) \
    do { \
        if ((expected) == (actual)) { \
            tests_passed++; \
        } else { \
            tests_failed++; \
            fprintf(stderr, "THẤT BẠI: Kỳ vọng %d, nhận %d\n", (expected), (actual)); \
        } \
    } while(0)

/*
 * Macro: ASSERT_TRUE
 * Kiểm tra điều kiện đúng
 */
#define ASSERT_TRUE(condition) \
    do { \
        if (condition) { \
            tests_passed++; \
        } else { \
            tests_failed++; \
            fprintf(stderr, "THẤT BẠI: Điều kiện không đúng\n"); \
        } \
    } while(0)

/*
 * Hàm: test_add
 * Test các hàm cộng
 */
void test_add(void)
{
    printf("\n=== Test hàm add ===\n");
    
    /* Test cộng hai số dương */
    ASSERT_EQUAL(5.0, add(2.0, 3.0), EPSILON);
    printf("✓ Test: 2 + 3 = 5\n");
    
    /* Test cộng số dương và số âm */
    ASSERT_EQUAL(1.0, add(5.0, -4.0), EPSILON);
    printf("✓ Test: 5 + (-4) = 1\n");
    
    /* Test cộng hai số âm */
    ASSERT_EQUAL(-7.0, add(-3.0, -4.0), EPSILON);
    printf("✓ Test: -3 + (-4) = -7\n");
}

/*
 * Hàm: test_subtract
 * Test các hàm trừ
 */
void test_subtract(void)
{
    printf("\n=== Test hàm subtract ===\n");
    
    /* Test trừ hai số */
    ASSERT_EQUAL(2.0, subtract(5.0, 3.0), EPSILON);
    printf("✓ Test: 5 - 3 = 2\n");
    
    /* Test trừ dẫn đến âm */
    ASSERT_EQUAL(-2.0, subtract(1.0, 3.0), EPSILON);
    printf("✓ Test: 1 - 3 = -2\n");
}

/*
 * Hàm: test_multiply
 * Test các hàm nhân
 */
void test_multiply(void)
{
    printf("\n=== Test hàm multiply ===\n");
    
    /* Test nhân hai số dương */
    ASSERT_EQUAL(12.0, multiply(3.0, 4.0), EPSILON);
    printf("✓ Test: 3 * 4 = 12\n");
    
    /* Test nhân với số âm */
    ASSERT_EQUAL(-12.0, multiply(3.0, -4.0), EPSILON);
    printf("✓ Test: 3 * (-4) = -12\n");
    
    /* Test nhân với 0 */
    ASSERT_EQUAL(0.0, multiply(5.0, 0.0), EPSILON);
    printf("✓ Test: 5 * 0 = 0\n");
}

/*
 * Hàm: test_divide
 * Test các hàm chia
 */
void test_divide(void)
{
    printf("\n=== Test hàm divide ===\n");
    
    /* Test chia bình thường */
    ASSERT_EQUAL(2.0, divide(6.0, 3.0), EPSILON);
    printf("✓ Test: 6 / 3 = 2\n");
    
    /* Test chia không hết */
    ASSERT_EQUAL(2.5, divide(5.0, 2.0), EPSILON);
    printf("✓ Test: 5 / 2 = 2.5\n");
    
    /* Test chia cho 0 - nên trả về NaN */
    double result = divide(5.0, 0.0);
    ASSERT_TRUE(isnan(result));
    printf("✓ Test: Chia cho 0 trả về NaN\n");
}

/*
 * Hàm: test_square
 * Test hàm bình phương
 */
void test_square(void)
{
    printf("\n=== Test hàm square ===\n");
    
    /* Test bình phương số dương */
    ASSERT_EQUAL(16.0, square(4.0), EPSILON);
    printf("✓ Test: 4^2 = 16\n");
    
    /* Test bình phương số âm */
    ASSERT_EQUAL(16.0, square(-4.0), EPSILON);
    printf("✓ Test: (-4)^2 = 16\n");
    
    /* Test bình phương 0 */
    ASSERT_EQUAL(0.0, square(0.0), EPSILON);
    printf("✓ Test: 0^2 = 0\n");
}

/*
 * Hàm: test_absolute
 * Test hàm giá trị tuyệt đối
 */
void test_absolute(void)
{
    printf("\n=== Test hàm absolute ===\n");
    
    /* Test giá trị tuyệt đối số dương */
    ASSERT_EQUAL(5.0, absolute(5.0), EPSILON);
    printf("✓ Test: |5| = 5\n");
    
    /* Test giá trị tuyệt đối số âm */
    ASSERT_EQUAL(5.0, absolute(-5.0), EPSILON);
    printf("✓ Test: |-5| = 5\n");
    
    /* Test giá trị tuyệt đối 0 */
    ASSERT_EQUAL(0.0, absolute(0.0), EPSILON);
    printf("✓ Test: |0| = 0\n");
}

/*
 * Hàm: test_is_even
 * Test hàm kiểm tra số chẵn
 */
void test_is_even(void)
{
    printf("\n=== Test hàm is_even ===\n");
    
    /* Test số chẵn dương */
    ASSERT_INT_EQUAL(1, is_even(4));
    printf("✓ Test: 4 là số chẵn\n");
    
    /* Test số lẻ dương */
    ASSERT_INT_EQUAL(0, is_even(5));
    printf("✓ Test: 5 là số lẻ\n");
    
    /* Test số chẵn âm */
    ASSERT_INT_EQUAL(1, is_even(-6));
    printf("✓ Test: -6 là số chẵn\n");
}

/*
 * Hàm: test_factorial
 * Test hàm giai thừa
 */
void test_factorial(void)
{
    printf("\n=== Test hàm factorial ===\n");
    
    /* Test 0! = 1 */
    ASSERT_INT_EQUAL(1, (int)factorial(0));
    printf("✓ Test: 0! = 1\n");
    
    /* Test 1! = 1 */
    ASSERT_INT_EQUAL(1, (int)factorial(1));
    printf("✓ Test: 1! = 1\n");
    
    /* Test 5! = 120 */
    ASSERT_INT_EQUAL(120, (int)factorial(5));
    printf("✓ Test: 5! = 120\n");
    
    /* Test 10! = 3628800 */
    ASSERT_INT_EQUAL(3628800, (int)factorial(10));
    printf("✓ Test: 10! = 3628800\n");
    
    /* Test -1! - nên trả về -1 */
    ASSERT_INT_EQUAL(-1, (int)factorial(-1));
    printf("✓ Test: (-1)! trả về lỗi (-1)\n");
}

/*
 * Hàm: main
 * Hàm chính chạy tất cả các test
 */
int main(void)
{
    printf("╔════════════════════════════════════════════════════════╗\n");
    printf("║      UNIT TEST - THƯƠNG VIỆN MATH_UTILS               ║\n");
    printf("║      Tuân thủ chuẩn C11                                ║\n");
    printf("╚════════════════════════════════════════════════════════╝\n");
    
    /* Chạy tất cả các test */
    test_add();
    test_subtract();
    test_multiply();
    test_divide();
    test_square();
    test_absolute();
    test_is_even();
    test_factorial();
    
    /* In kết quả tổng cộng */
    printf("\n╔════════════════════════════════════════════════════════╗\n");
    printf("║                  KẾT QUẢ TEST                         ║\n");
    printf("╠════════════════════════════════════════════════════════╣\n");
    printf("║  Tổng số test thành công: %d\n", tests_passed);
    printf("║  Tổng số test thất bại:   %d\n", tests_failed);
    printf("║  Tổng số test:            %d\n", tests_passed + tests_failed);
    
    if (tests_failed == 0) {
        printf("║  Trạng thái: ✓ TẤT CẢ TEST THÀNH CÔNG\n");
    } else {
        printf("║  Trạng thái: ✗ CÓ TEST THẤT BẠI\n");
    }
    printf("╚════════════════════════════════════════════════════════╝\n");
    
    /* Trả về 0 nếu tất cả test thành công, 1 nếu có test thất bại */
    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
