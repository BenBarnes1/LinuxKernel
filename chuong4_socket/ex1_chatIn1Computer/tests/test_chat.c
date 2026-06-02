#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../src/chat_utils.h"

// Test counters
int tests_passed = 0;
int tests_failed = 0;

/**
 * Macro for simple test assertion
 */
#define TEST_ASSERT(condition, test_name) \
    do { \
        if (condition) { \
            printf("[PASS] %s\n", test_name); \
            tests_passed++; \
        } else { \
            printf("[FAIL] %s\n", test_name); \
            tests_failed++; \
        } \
    } while(0)

/**
 * Test: Remove newline from string
 */
void test_remove_newline(void) {
    printf("\n--- Testing remove_newline() ---\n");
    
    // Test 1: Remove newline
    char str1[20] = "Hello\n";
    remove_newline(str1);
    TEST_ASSERT(strcmp(str1, "Hello") == 0, 
                "remove_newline: string with newline");
    
    // Test 2: String without newline
    char str2[20] = "Hello";
    remove_newline(str2);
    TEST_ASSERT(strcmp(str2, "Hello") == 0, 
                "remove_newline: string without newline");
    
    // Test 3: Empty string
    char str3[5] = "";
    remove_newline(str3);
    TEST_ASSERT(strcmp(str3, "") == 0, 
                "remove_newline: empty string");
    
    // Test 4: Only newline
    char str4[5] = "\n";
    remove_newline(str4);
    TEST_ASSERT(strcmp(str4, "") == 0, 
                "remove_newline: only newline");
    
    // Test 5: NULL pointer handling
    int result = remove_newline(NULL);
    TEST_ASSERT(result == -1, 
                "remove_newline: NULL pointer returns -1");
}

/**
 * Test: Validate message length and content
 */
void test_validate_message(void) {
    printf("\n--- Testing validate_message() ---\n");
    
    // Test 1: Valid message
    int result = validate_message("Hello");
    TEST_ASSERT(result == 1, 
                "validate_message: valid message");
    
    // Test 2: Empty string
    result = validate_message("");
    TEST_ASSERT(result == 0, 
                "validate_message: empty string returns 0");
    
    // Test 3: Whitespace only
    result = validate_message("   \t  ");
    TEST_ASSERT(result == 0, 
                "validate_message: whitespace only returns 0");
    
    // Test 4: NULL pointer
    result = validate_message(NULL);
    TEST_ASSERT(result == -1, 
                "validate_message: NULL pointer returns -1");
    
    // Test 5: Very long message (exceeds MAX_MESSAGE_LENGTH)
    char long_msg[MAX_MESSAGE_LENGTH + 10];
    memset(long_msg, 'a', MAX_MESSAGE_LENGTH + 5);
    long_msg[MAX_MESSAGE_LENGTH + 5] = '\0';
    result = validate_message(long_msg);
    TEST_ASSERT(result == -1, 
                "validate_message: message too long returns -1");
    
    // Test 6: Message at maximum length
    char max_msg[MAX_MESSAGE_LENGTH + 1];
    memset(max_msg, 'a', MAX_MESSAGE_LENGTH - 1);
    max_msg[MAX_MESSAGE_LENGTH - 1] = '\0';
    result = validate_message(max_msg);
    TEST_ASSERT(result == 1, 
                "validate_message: message at max length");
    
    // Test 7: Message with newline and valid content
    char msg_with_newline[100] = "Hello\n";
    result = validate_message(msg_with_newline);
    TEST_ASSERT(result == 1, 
                "validate_message: message with newline");
}

/**
 * Test: Check exit command
 */
void test_is_exit_command(void) {
    printf("\n--- Testing is_exit_command() ---\n");
    
    // Test 1: "exit" command (lowercase)
    int result = is_exit_command("exit");
    TEST_ASSERT(result == 1, 
                "is_exit_command: 'exit' (lowercase)");
    
    // Test 2: "EXIT" command (uppercase)
    result = is_exit_command("EXIT");
    TEST_ASSERT(result == 1, 
                "is_exit_command: 'EXIT' (uppercase)");
    
    // Test 3: "Exit" command (mixed case)
    result = is_exit_command("Exit");
    TEST_ASSERT(result == 1, 
                "is_exit_command: 'Exit' (mixed case)");
    
    // Test 4: "exit" with newline
    char exit_with_newline[10] = "exit\n";
    result = is_exit_command(exit_with_newline);
    TEST_ASSERT(result == 1, 
                "is_exit_command: 'exit' with newline");
    
    // Test 5: "exit" with spaces
    result = is_exit_command("exit ");
    TEST_ASSERT(result == 0, 
                "is_exit_command: 'exit ' with trailing space");
    
    // Test 6: Not exit command
    result = is_exit_command("Hello");
    TEST_ASSERT(result == 0, 
                "is_exit_command: 'Hello' is not exit");
    
    // Test 7: NULL pointer
    result = is_exit_command(NULL);
    TEST_ASSERT(result == 0, 
                "is_exit_command: NULL pointer returns 0");
    
    // Test 8: Empty string
    result = is_exit_command("");
    TEST_ASSERT(result == 0, 
                "is_exit_command: empty string returns 0");
}

/**
 * Test: Trim whitespace
 */
void test_trim_whitespace(void) {
    printf("\n--- Testing trim_whitespace() ---\n");
    
    // Test 1: Leading whitespace
    char str1[50] = "   Hello";
    char *result = trim_whitespace(str1);
    TEST_ASSERT(strcmp(result, "Hello") == 0, 
                "trim_whitespace: leading whitespace");
    
    // Test 2: Trailing whitespace
    char str2[50] = "Hello   ";
    result = trim_whitespace(str2);
    TEST_ASSERT(strcmp(result, "Hello") == 0, 
                "trim_whitespace: trailing whitespace");
    
    // Test 3: Both leading and trailing
    char str3[50] = "  Hello World  ";
    result = trim_whitespace(str3);
    TEST_ASSERT(strcmp(result, "Hello World") == 0, 
                "trim_whitespace: both leading and trailing");
    
    // Test 4: No whitespace
    char str4[50] = "Hello";
    result = trim_whitespace(str4);
    TEST_ASSERT(strcmp(result, "Hello") == 0, 
                "trim_whitespace: no whitespace");
    
    // Test 5: NULL pointer
    result = trim_whitespace(NULL);
    TEST_ASSERT(result == NULL, 
                "trim_whitespace: NULL pointer returns NULL");
    
    // Test 6: Only whitespace and tabs
    char str6[50] = "\t\t  \t";
    result = trim_whitespace(str6);
    TEST_ASSERT(strlen(result) == 0, 
                "trim_whitespace: only whitespace");
}

/**
 * Test: Integration test for message validation workflow
 */
void test_message_workflow(void) {
    printf("\n--- Testing Message Workflow ---\n");
    
    char buffer[MAX_BUFFER_SIZE];
    
    // Scenario 1: Receive message, validate, process
    strcpy(buffer, "Hello Server\n");
    remove_newline(buffer);
    int valid = validate_message(buffer);
    int is_exit = is_exit_command(buffer);
    TEST_ASSERT(valid == 1 && is_exit == 0, 
                "workflow: valid non-exit message");
    
    // Scenario 2: Receive exit command
    strcpy(buffer, "exit\n");
    remove_newline(buffer);
    valid = validate_message(buffer);
    is_exit = is_exit_command(buffer);
    TEST_ASSERT(valid == 1 && is_exit == 1, 
                "workflow: exit command");
    
    // Scenario 3: Receive empty message (should reject)
    strcpy(buffer, "\n");
    remove_newline(buffer);
    valid = validate_message(buffer);
    TEST_ASSERT(valid == 0, 
                "workflow: empty message rejected");
    
    // Scenario 4: Receive overly long message
    memset(buffer, 'a', MAX_MESSAGE_LENGTH + 2);
    buffer[MAX_MESSAGE_LENGTH + 2] = '\0';
    valid = validate_message(buffer);
    TEST_ASSERT(valid == -1, 
                "workflow: long message rejected");
}

int main(void) {
    printf("=====================================\n");
    printf("   Chat Utils Unit Test Suite\n");
    printf("=====================================\n");
    
    test_remove_newline();
    test_validate_message();
    test_is_exit_command();
    test_trim_whitespace();
    test_message_workflow();
    
    printf("\n=====================================\n");
    printf("Test Results: %d PASSED, %d FAILED\n", tests_passed, tests_failed);
    printf("=====================================\n");
    
    if (tests_failed > 0) {
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}
