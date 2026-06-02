#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <errno.h>
#include "../src/file_utils.h"

#define TEST_FILE "test_input.bin"
#define TEST_OUTPUT "test_output.bin"

/* Test results tracking */
static int tests_passed = 0;
static int tests_failed = 0;

/**
 * Assert helper function
 */
void assert_true(int condition, const char *test_name) {
    if (condition) {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    } else {
        printf("[FAIL] %s\n", test_name);
        tests_failed++;
    }
}

void assert_equal(off_t actual, off_t expected, const char *test_name) {
    if (actual == expected) {
        printf("[PASS] %s (got %ld)\n", test_name, (long)actual);
        tests_passed++;
    } else {
        printf("[FAIL] %s (expected %ld, got %ld)\n", test_name,
               (long)expected, (long)actual);
        tests_failed++;
    }
}

/**
 * Create test file with known content
 */
int create_test_file(const char *filename, size_t size) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        fprintf(stderr, "Cannot create test file: %s\n", strerror(errno));
        return -1;
    }

    /* Write pseudo-random data */
    for (size_t i = 0; i < size; i++) {
        unsigned char byte = (unsigned char)((i * 7 + 13) % 256);
        if (fwrite(&byte, 1, 1, fp) != 1) {
            fprintf(stderr, "Write failed: %s\n", strerror(errno));
            fclose(fp);
            return -1;
        }
    }

    fclose(fp);
    return 0;
}

/**
 * Test: get_file_size
 */
void test_get_file_size(void) {
    printf("\n--- Test: get_file_size ---\n");

    /* Create test file with known size */
    size_t expected_size = 12345;
    assert_true(create_test_file(TEST_FILE, expected_size) == 0,
                "Create test file");

    /* Test get_file_size */
    off_t actual_size = get_file_size(TEST_FILE);
    assert_equal(actual_size, (off_t)expected_size,
                 "get_file_size returns correct size");

    /* Test non-existent file */
    off_t result = get_file_size("/nonexistent/file.txt");
    assert_true(result == -1, "get_file_size returns -1 for non-existent file");

    /* Cleanup */
    unlink(TEST_FILE);
}

/**
 * Test: calculate_checksum
 */
void test_calculate_checksum(void) {
    printf("\n--- Test: calculate_checksum ---\n");

    /* Create test file */
    assert_true(create_test_file(TEST_FILE, 1000) == 0,
                "Create test file");

    /* Calculate checksum twice - should be consistent */
    uint32_t checksum1 = calculate_checksum(TEST_FILE);
    uint32_t checksum2 = calculate_checksum(TEST_FILE);

    assert_true(checksum1 != 0, "Checksum is not zero");
    assert_true(checksum1 == checksum2,
                "Checksum is consistent across multiple calls");

    /* Modify file and verify checksum changes */
    FILE *fp = fopen(TEST_FILE, "r+b");
    if (fp != NULL) {
        fseek(fp, 0, SEEK_SET);
        unsigned char byte = 0xFF;
        fwrite(&byte, 1, 1, fp);
        fclose(fp);

        uint32_t checksum3 = calculate_checksum(TEST_FILE);
        assert_true(checksum1 != checksum3,
                    "Checksum changes after file modification");
    }

    /* Cleanup */
    unlink(TEST_FILE);
}

/**
 * Test: Large file handling
 */
void test_large_file(void) {
    printf("\n--- Test: Large file handling ---\n");

    /* Create large test file (1MB) */
    size_t large_size = 1024 * 1024;
    assert_true(create_test_file(TEST_FILE, large_size) == 0,
                "Create 1MB test file");

    off_t size = get_file_size(TEST_FILE);
    assert_equal(size, (off_t)large_size,
                 "Large file size detected correctly");

    uint32_t checksum = calculate_checksum(TEST_FILE);
    assert_true(checksum != 0, "Checksum calculated for large file");

    /* Cleanup */
    unlink(TEST_FILE);
}

/**
 * Test: Edge case - zero size file
 */
void test_zero_size_file(void) {
    printf("\n--- Test: Zero size file ---\n");

    assert_true(create_test_file(TEST_FILE, 0) == 0,
                "Create zero-size file");

    off_t size = get_file_size(TEST_FILE);
    assert_equal(size, 0LL, "Zero-size file size is correct");

    uint32_t checksum = calculate_checksum(TEST_FILE);
    assert_true(checksum == 0, "Checksum of empty file is 0");

    /* Cleanup */
    unlink(TEST_FILE);
}

/**
 * Test: Edge case - small file
 */
void test_small_file(void) {
    printf("\n--- Test: Small file (<CHUNK_SIZE) ---\n");

    /* Create file smaller than CHUNK_SIZE */
    size_t small_size = 100;
    assert_true(create_test_file(TEST_FILE, small_size) == 0,
                "Create small test file");

    off_t size = get_file_size(TEST_FILE);
    assert_equal(size, (off_t)small_size,
                 "Small file size correct");

    uint32_t checksum = calculate_checksum(TEST_FILE);
    assert_true(checksum != 0, "Checksum calculated for small file");

    /* Cleanup */
    unlink(TEST_FILE);
}

/**
 * Test: File across multiple CHUNK_SIZE boundaries
 */
void test_multi_chunk_file(void) {
    printf("\n--- Test: Multi-chunk file (>5*CHUNK_SIZE) ---\n");

    /* Create file larger than 5 chunks */
    size_t multi_size = CHUNK_SIZE * 5 + 512;
    assert_true(create_test_file(TEST_FILE, multi_size) == 0,
                "Create multi-chunk test file");

    off_t size = get_file_size(TEST_FILE);
    assert_equal(size, (off_t)multi_size,
                 "Multi-chunk file size correct");

    uint32_t checksum = calculate_checksum(TEST_FILE);
    assert_true(checksum != 0, "Checksum calculated for multi-chunk file");

    /* Cleanup */
    unlink(TEST_FILE);
}

/**
 * Test: Protocol constants
 */
void test_protocol_constants(void) {
    printf("\n--- Test: Protocol constants ---\n");

    assert_true(CHUNK_SIZE == 4096, "CHUNK_SIZE is 4096");
    assert_true(MAX_FILENAME == 256, "MAX_FILENAME is 256");
    assert_true(PROTOCOL_VERSION == 1, "PROTOCOL_VERSION is 1");

    size_t expected_header_size = 256 + 4 + 4 + 4;  /* filename + version + size + checksum */
    assert_true(sizeof(FileHeader) > 0,
                "FileHeader struct is defined");
}

/**
 * Main test runner
 */
int main(void) {
    printf("========================================\n");
    printf("File Transfer Utility - Unit Tests\n");
    printf("========================================\n");

    test_protocol_constants();
    test_get_file_size();
    test_calculate_checksum();
    test_zero_size_file();
    test_small_file();
    test_multi_chunk_file();
    test_large_file();

    /* Print summary */
    printf("\n========================================\n");
    printf("Test Results Summary\n");
    printf("========================================\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);
    printf("Total:  %d\n", tests_passed + tests_failed);
    printf("========================================\n");

    if (tests_failed > 0) {
        printf("FAILURE: Some tests failed\n");
        return EXIT_FAILURE;
    } else {
        printf("SUCCESS: All tests passed\n");
        return EXIT_SUCCESS;
    }
}
