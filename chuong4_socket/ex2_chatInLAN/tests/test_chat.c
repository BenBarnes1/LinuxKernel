#define _POSIX_C_SOURCE 200809L

#include "../src/chat_utils.h"
#include <assert.h>

#define TEST_BUFFER_SIZE 1024

void test_trim_newline(void) {
    printf("[TEST] trim_newline: ");
    
    char test1[50] = "hello\n";
    trim_newline(test1);
    assert(strcmp(test1, "hello") == 0);
    
    char test2[50] = "world";
    trim_newline(test2);
    assert(strcmp(test2, "world") == 0);
    
    char test3[50] = "\n";
    trim_newline(test3);
    assert(strcmp(test3, "") == 0);
    
    trim_newline(NULL);  /* Should not crash */
    
    printf("PASSED\n");
}

void test_is_valid_ip(void) {
    printf("[TEST] is_valid_ip: ");
    
    /* Valid IPs */
    assert(is_valid_ip("127.0.0.1") == 1);
    assert(is_valid_ip("192.168.1.1") == 1);
    assert(is_valid_ip("0.0.0.0") == 1);
    assert(is_valid_ip("255.255.255.255") == 1);
    
    /* Invalid IPs */
    assert(is_valid_ip("256.0.0.1") == 0);
    assert(is_valid_ip("192.168.1") == 0);
    assert(is_valid_ip("not.an.ip.addr") == 0);
    assert(is_valid_ip("") == 0);
    assert(is_valid_ip(NULL) == 0);
    
    printf("PASSED\n");
}

void test_buffer_overflow_protection(void) {
    printf("[TEST] buffer_overflow_protection: ");
    
    /* Allocate buffer large enough for test data */
    char buffer[TEST_BUFFER_SIZE];
    memset(buffer, 0, TEST_BUFFER_SIZE);
    
    /* Create a long string (but within buffer size) */
    char long_message[BUFFER_SIZE];
    memset(long_message, 'A', BUFFER_SIZE - 2);
    long_message[BUFFER_SIZE - 2] = '\n';
    long_message[BUFFER_SIZE - 1] = '\0';
    
    /* Copy to buffer (simulating receive) */
    strcpy(buffer, long_message);
    trim_newline(buffer);
    
    /* Check that string is properly null-terminated */
    assert(strlen(buffer) == BUFFER_SIZE - 2);
    assert(buffer[BUFFER_SIZE - 2] == '\0');
    
    printf("PASSED\n");
}

void test_socket_creation(void) {
    printf("[TEST] socket_creation: ");
    
    /* Test with invalid IP */
    int result = create_client_socket("invalid.ip.address", PORT);
    assert(result == -1);
    
    /* Test valid but unreachable IP (socket created but not connected) */
    /* We skip this test to avoid hanging */
    
    printf("PASSED\n");
}

void run_all_tests(void) {
    printf("\n=== Running Unit Tests for Chat Application ===\n\n");
    
    test_trim_newline();
    test_is_valid_ip();
    test_buffer_overflow_protection();
    test_socket_creation();
    
    printf("\n=== All Tests Completed Successfully ===\n\n");
}

int main(void) {
    run_all_tests();
    return EXIT_SUCCESS;
}
