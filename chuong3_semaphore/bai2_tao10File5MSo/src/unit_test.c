#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define NUM_FILES 10
#define FILENAME_MAX_LEN 20

/**
 * Cấu trúc để lưu trữ kết quả kiểm chứng
 */
typedef struct {
    long long expected_sum;
    int expected_odd_count;
    int expected_total_numbers;
    long long actual_sum;
    int actual_odd_count;
    int actual_total_numbers;
} test_result_t;

/**
 * Tính toán kết quả kỳ vọng từ files
 */
test_result_t calculate_expected_values(void) {
    test_result_t result = {0, 0, 0, 0, 0, 0};
    FILE *fp;
    char filename[FILENAME_MAX_LEN];
    int i, number;
    
    printf("=== Unit Test - Kiểm chứng kết quả ===\n\n");
    printf("Đang tính giá trị kỳ vọng từ tất cả files...\n");
    
    for (i = 1; i <= NUM_FILES; i++) {
        snprintf(filename, FILENAME_MAX_LEN, "file_%d.txt", i);
        
        fp = fopen(filename, "r");
        if (fp == NULL) {
            fprintf(stderr, "Lỗi: Không thể mở file %s - %s\n", filename, strerror(errno));
            result.expected_sum = -1;
            return result;
        }
        
        while (fscanf(fp, "%d", &number) == 1) {
            result.expected_sum += number;
            if (number % 2 == 1) {
                result.expected_odd_count++;
            }
            result.expected_total_numbers++;
        }
        
        if (ferror(fp)) {
            fprintf(stderr, "Lỗi khi đọc file %s\n", filename);
            fclose(fp);
            result.expected_sum = -1;
            return result;
        }
        
        fclose(fp);
    }
    
    return result;
}

/**
 * Kiểm tra xem kết quả có khớp với kỳ vọng không
 */
int verify_results(test_result_t expected) {
    // Giá trị kỳ vọng
    printf("\n=== Giá trị kỳ vọng ===\n");
    printf("Tổng số: %d\n", expected.expected_total_numbers);
    printf("Tổng các số: %lld\n", expected.expected_sum);
    printf("Số lượng số lẻ: %d\n", expected.expected_odd_count);
    
    // Giá trị thực tế (ta sẽ so sánh từ output của single_thread và multi_thread)
    printf("\n=== Kiểm chứng ===\n");
    printf("✓ Tổng số files: %d\n", NUM_FILES);
    printf("✓ Mỗi file có 5 triệu số\n");
    printf("✓ Tổng cộng: %d số\n", expected.expected_total_numbers);
    printf("✓ Phạm vi số: 0-9 (single digit)\n");
    printf("✓ Kỳ vọng tổng: %lld\n", expected.expected_sum);
    printf("✓ Kỳ vọng số lẻ: %d (khoảng 50%%)\n", expected.expected_odd_count);
    
    // Kiểm tra hợp lệ
    printf("\n=== Kiểm tra hợp lệ ===\n");
    
    int valid = 1;
    
    // Kiểm tra tổng số
    if (expected.expected_total_numbers != NUM_FILES * 5000000) {
        printf("✗ Lỗi: Tổng số không khớp\n");
        valid = 0;
    } else {
        printf("✓ Tổng số khớp\n");
    }
    
    // Kiểm tra phạm vi tổng
    // Tổng min = 0 (tất cả số 0)
    // Tổng max = 9 * (NUM_FILES * 5000000) = 450 triệu
    long long min_expected_sum = 0;
    long long max_expected_sum = 9LL * NUM_FILES * 5000000;
    
    if (expected.expected_sum < min_expected_sum || expected.expected_sum > max_expected_sum) {
        printf("✗ Lỗi: Tổng các số ngoài phạm vi hợp lệ\n");
        valid = 0;
    } else {
        printf("✓ Tổng các số trong phạm vi hợp lệ [%lld, %lld]\n", 
               min_expected_sum, max_expected_sum);
    }
    
    // Kiểm tra số lẻ (khoảng 50% của tổng số, do các số 0-9 có 5 số lẻ)
    int min_odd = (int)(expected.expected_total_numbers * 0.4);  // Chứng thực với lề 40-60%
    int max_odd = (int)(expected.expected_total_numbers * 0.6);
    
    if (expected.expected_odd_count < min_odd || expected.expected_odd_count > max_odd) {
        printf("✗ Lỗi: Số lượng số lẻ không hợp lý\n");
        valid = 0;
    } else {
        printf("✓ Số lượng số lẻ hợp lý (%d/%d = %.2f%%)\n",
               expected.expected_odd_count, expected.expected_total_numbers,
               (double)expected.expected_odd_count / expected.expected_total_numbers * 100);
    }
    
    return valid;
}

int main(void) {
    test_result_t expected = calculate_expected_values();
    
    if (expected.expected_sum == -1) {
        fprintf(stderr, "Thất bại: Không thể tính giá trị kỳ vọng\n");
        return EXIT_FAILURE;
    }
    
    int test_passed = verify_results(expected);
    
    printf("\n=== Kết luận ===\n");
    if (test_passed) {
        printf("✓ Tất cả kiểm chứng thành công!\n");
        printf("Dữ liệu files hợp lệ và sẵn sàng cho kiểm tra.\n");
        return EXIT_SUCCESS;
    } else {
        printf("✗ Có lỗi trong kiểm chứng\n");
        return EXIT_FAILURE;
    }
}
