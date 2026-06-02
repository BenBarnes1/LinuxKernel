/*
 * =============================================================================
 * Unit Test: Kiểm chứng kết quả đếm số lẻ
 * =============================================================================
 * Mô tả: Kiểm tra tính chính xác của kết quả với các dải số nhỏ hơn
 * =============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

/*
 * Hàm tính số lẻ từ 1 đến n (công thức toán học)
 * Số lẻ từ 1 đến n = (n + 1) / 2 (nếu n là lẻ)
 *                  = n / 2 (nếu n là chẵn)
 */
unsigned long long calculate_odd_count(unsigned long long n) {
    if (n % 2 == 1) {
        return (n + 1) / 2;
    } else {
        return n / 2;
    }
}

/*
 * Hàm đếm bằng vòng lặp (kiểm tra)
 */
unsigned long long count_odd_by_loop(unsigned long long n) {
    unsigned long long count = 0;
    unsigned long long i;
    
    for (i = 1; i <= n; i += 2) {
        count++;
    }
    
    return count;
}

/*
 * Hàm test
 */
void test_odd_count() {
    printf("========================================================\n");
    printf("  UNIT TEST: Kiểm chứng tính chính xác\n");
    printf("========================================================\n\n");
    
    // Test 1: Với n = 10
    unsigned long long n1 = 10;
    unsigned long long expected1 = 5;  // 1, 3, 5, 7, 9
    unsigned long long result1_loop = count_odd_by_loop(n1);
    unsigned long long result1_formula = calculate_odd_count(n1);
    
    printf("Test 1: n = %llu\n", n1);
    printf("  Kết quả bằng vòng lặp: %llu\n", result1_loop);
    printf("  Kết quả bằng công thức: %llu\n", result1_formula);
    printf("  Kỳ vọng: %llu\n", expected1);
    assert(result1_loop == expected1);
    assert(result1_formula == expected1);
    printf("  ✓ PASSED\n\n");
    
    // Test 2: Với n = 100
    unsigned long long n2 = 100;
    unsigned long long expected2 = 50;  // 1, 3, 5, ..., 99
    unsigned long long result2_loop = count_odd_by_loop(n2);
    unsigned long long result2_formula = calculate_odd_count(n2);
    
    printf("Test 2: n = %llu\n", n2);
    printf("  Kết quả bằng vòng lặp: %llu\n", result2_loop);
    printf("  Kết quả bằng công thức: %llu\n", result2_formula);
    printf("  Kỳ vọng: %llu\n", expected2);
    assert(result2_loop == expected2);
    assert(result2_formula == expected2);
    printf("  ✓ PASSED\n\n");
    
    // Test 3: Với n = 1001 (lẻ)
    unsigned long long n3 = 1001;
    unsigned long long expected3 = 501;  // 1, 3, 5, ..., 1001
    unsigned long long result3_loop = count_odd_by_loop(n3);
    unsigned long long result3_formula = calculate_odd_count(n3);
    
    printf("Test 3: n = %llu (số lẻ)\n", n3);
    printf("  Kết quả bằng vòng lặp: %llu\n", result3_loop);
    printf("  Kết quả bằng công thức: %llu\n", result3_formula);
    printf("  Kỳ vọng: %llu\n", expected3);
    assert(result3_loop == expected3);
    assert(result3_formula == expected3);
    printf("  ✓ PASSED\n\n");
    
    // Test 4: Với n = 1,000,000 (1 triệu)
    unsigned long long n4 = 1000000;
    unsigned long long expected4 = 500000;
    unsigned long long result4_formula = calculate_odd_count(n4);
    
    printf("Test 4: n = %llu (1 triệu)\n", n4);
    printf("  Kết quả bằng công thức: %llu\n", result4_formula);
    printf("  Kỳ vọng: %llu\n", expected4);
    assert(result4_formula == expected4);
    printf("  ✓ PASSED\n\n");
    
    // Test 5: Tính toán cho 100 tỷ
    unsigned long long n5 = 100000000000ULL;
    unsigned long long expected5 = 50000000000ULL;
    unsigned long long result5_formula = calculate_odd_count(n5);
    
    printf("Test 5: n = %llu (100 tỷ)\n", n5);
    printf("  Kết quả bằng công thức: %llu\n", result5_formula);
    printf("  Kỳ vọng: %llu\n", expected5);
    assert(result5_formula == expected5);
    printf("  ✓ PASSED\n\n");
    
    printf("========================================================\n");
    printf("  Tất cả test đã PASSED! Kết quả chính xác.\n");
    printf("  Kết luận: Khi đếm số lẻ từ 1 đến 100 tỷ, kết quả\n");
    printf("           phải là 50 tỷ (50,000,000,000)\n");
    printf("========================================================\n\n");
}

/*
 * Hàm main
 */
int main() {
    test_odd_count();
    return 0;
}
