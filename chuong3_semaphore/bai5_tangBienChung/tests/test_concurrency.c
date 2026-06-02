#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COUNTER 30 /* 3 threads * 10 iterations */
#define BUFFER_SIZE 256

typedef struct {
    int found[MAX_COUNTER + 1];  /* 0 = not found, 1 = found once, >1 = duplicate */
    int total_lines;
    int errors;
} test_result_t;

/* Kiểm tra file */
test_result_t* check_output_file(const char *filename)
{
    FILE *fp;
    char line[BUFFER_SIZE];
    int counter_value;
    test_result_t *result = (test_result_t *)malloc(sizeof(test_result_t));

    if (result == NULL) {
        perror("malloc");
        return NULL;
    }

    memset(result->found, 0, sizeof(result->found));
    result->total_lines = 0;
    result->errors = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        free(result);
        return NULL;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        result->total_lines++;

        /* Parse: "Thread X: counter = Y" */
        if (sscanf(line, "Thread %*d: counter = %d", &counter_value) == 1) {
            if (counter_value >= 1 && counter_value <= MAX_COUNTER) {
                result->found[counter_value]++;
            } else {
                printf("  ❌ Giá trị ngoài phạm vi: %d (dòng: %s)\n", counter_value, line);
                result->errors++;
            }
        } else {
            printf("  ⚠️  Không parse được dòng: %s\n", line);
        }
    }

    fclose(fp);
    return result;
}

/* In kết quả kiểm tra */
void print_test_results(const char *filename, test_result_t *result)
{
    int missing_count = 0;
    int duplicate_count = 0;

    printf("\n📄 Kiểm tra file: %s\n", filename);
    printf("   Tổng dòng: %d\n", result->total_lines);

    /* Kiểm tra các số bị mất hoặc trùng lặp */
    for (int i = 1; i <= MAX_COUNTER; i++) {
        if (result->found[i] == 0) {
            printf("  ❌ Số %d bị mất\n", i);
            missing_count++;
            result->errors++;
        } else if (result->found[i] > 1) {
            printf("  ❌ Số %d trùng lặp %d lần\n", i, result->found[i]);
            duplicate_count++;
            result->errors++;
        }
    }

    if (missing_count == 0 && duplicate_count == 0 && result->errors == 0) {
        printf("  ✅ Kiểm tra PASS: Không có mất dòng, trùng số hoặc nhảy số\n");
    } else {
        printf("  ❌ Kiểm tra FAIL: %d lỗi phát hiện (Mất: %d, Trùng: %d)\n", 
               result->errors, missing_count, duplicate_count);
    }
}

int main(void)
{
    test_result_t *result1;
    test_result_t *result2;
    int total_errors = 0;

    printf("=== Unit Test: Kiểm tra Concurrency ===\n");
    printf("Kiểm tra xem file output có bị mất dòng, trùng số hoặc nhảy số không\n");

    result1 = check_output_file("bin/output1.txt");
    if (result1 == NULL) {
        fprintf(stderr, "Lỗi: Không thể đọc bin/output1.txt\n");
        return EXIT_FAILURE;
    }

    result2 = check_output_file("bin/output2.txt");
    if (result2 == NULL) {
        fprintf(stderr, "Lỗi: Không thể đọc bin/output2.txt\n");
        free(result1);
        return EXIT_FAILURE;
    }

    print_test_results("bin/output1.txt", result1);
    print_test_results("bin/output2.txt", result2);

    total_errors = result1->errors + result2->errors;

    printf("\n=== Kết quả cuối cùng ===\n");
    if (total_errors == 0) {
        printf("✅ TẤT CẢ CÁC TEST ĐẬU\n");
        printf("Dữ liệu ghi vào file không bị ảnh hưởng bởi Race Condition\n");
    } else {
        printf("❌ CÓ %d LỖI PHÁT HIỆN\n", total_errors);
        printf("Cảnh báo: Có thể xảy ra Race Condition\n");
    }

    free(result1);
    free(result2);

    return (total_errors == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
