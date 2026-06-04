#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#define ASSERT_EQ(actual, expected, msg) \
    do { \
        if ((actual) != (expected)) { \
            printf("FAIL: %s (got %d, expected %d)\n", msg, (int)actual, (int)expected); \
        } else { \
            printf("PASS: %s\n", msg); \
        } \
    } while(0)

int is_readonly_logic(mode_t mode) {
    return !(mode & (S_IWUSR | S_IWGRP | S_IWOTH));
}

int main(void) {
    printf("=== UNIT TEST: LOGIC LỌC QUYỀN READ-ONLY ===\n");
    
    ASSERT_EQ(is_readonly_logic(0444), 1, "Mode 0444 (r--r--r--) -> ĐÚNG là Read-only");
    ASSERT_EQ(is_readonly_logic(0664), 0, "Mode 0664 (rw-rw-r--) -> KHÔNG PHẢI Read-only");
    ASSERT_EQ(is_readonly_logic(0400), 1, "Mode 0400 (r--------) -> ĐÚNG là Read-only");
    ASSERT_EQ(is_readonly_logic(0777), 0, "Mode 0777 (rwxrwxrwx) -> KHÔNG PHẢI Read-only");
    
    return EXIT_SUCCESS;
}
