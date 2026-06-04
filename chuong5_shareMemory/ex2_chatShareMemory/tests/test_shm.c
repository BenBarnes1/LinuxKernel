#include "../src/shm_utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

/* Test counter */
static int tests_passed = 0;
static int tests_failed = 0;

/* Test utility macros */
#define ASSERT_EQ(actual, expected, msg) \
    do { \
        if ((actual) != (expected)) { \
            printf("FAIL: %s (got %d, expected %d)\n", msg, (int)(actual), (int)(expected)); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", msg); \
            tests_passed++; \
        } \
    } while (0)

#define ASSERT_STR_EQ(actual, expected, msg) \
    do { \
        if (strcmp((actual), (expected)) != 0) { \
            printf("FAIL: %s (got '%s', expected '%s')\n", msg, actual, expected); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", msg); \
            tests_passed++; \
        } \
    } while (0)

#define ASSERT_NOT_NULL(ptr, msg) \
    do { \
        if ((ptr) == NULL) { \
            printf("FAIL: %s (pointer is NULL)\n", msg); \
            tests_failed++; \
        } else { \
            printf("PASS: %s\n", msg); \
            tests_passed++; \
        } \
    } while (0)

/* Test 1: Message initialization */
void test_message_init(void) {
    printf("\n=== Test 1: Message Initialization ===\n");
    
    Message msg;
    memset(&msg, 0, sizeof(Message));
    
    message_init(&msg, "TestUser", "Hello World");
    
    ASSERT_STR_EQ(msg.sender, "TestUser", "Sender name should be 'TestUser'");
    ASSERT_STR_EQ(msg.message, "Hello World", "Message content should be 'Hello World'");
    ASSERT_EQ(msg.status, 1, "Status should be 1 (filled)");
}

/* Test 2: Long message truncation */
void test_message_truncation(void) {
    printf("\n=== Test 2: Message Truncation ===\n");
    
    Message msg;
    memset(&msg, 0, sizeof(Message));
    
    char long_text[500];
    memset(long_text, 'A', 499);
    long_text[499] = '\0';
    
    message_init(&msg, "User", long_text);
    
    /* Should be truncated to MAX_MESSAGE_LEN - 1 */
    ASSERT_EQ(strlen(msg.message), MAX_MESSAGE_LEN - 1, 
              "Long message should be truncated");
    ASSERT_EQ(msg.message[MAX_MESSAGE_LEN - 1], '\0', 
              "Message should be null-terminated");
}

/* Test 3: Message structure size */
void test_message_size(void) {
    printf("\n=== Test 3: Message Structure Size ===\n");
    
    size_t expected_size = MAX_SENDER_LEN + MAX_MESSAGE_LEN + 
                           sizeof(int) + sizeof(int);
    size_t actual_size = sizeof(Message);
    
    printf("Message struct size: %zu bytes\n", actual_size);
    ASSERT_EQ(actual_size, expected_size, "Message structure size should match expected");
}

/* Test 4: Message array in simulated memory */
void test_message_array(void) {
    printf("\n=== Test 4: Message Array in Simulated Memory ===\n");
    
    /* Simulate shared memory with array of messages */
    char buffer[10 * sizeof(Message)];
    memset(buffer, 0, sizeof(buffer));
    
    Message *msg_array = (Message *)buffer;
    
    /* Initialize some messages */
    message_init(&msg_array[0], "Alice", "First message");
    message_init(&msg_array[1], "Bob", "Second message");
    
    ASSERT_STR_EQ(msg_array[0].sender, "Alice", "First message sender");
    ASSERT_STR_EQ(msg_array[0].message, "First message", "First message content");
    ASSERT_STR_EQ(msg_array[1].sender, "Bob", "Second message sender");
    ASSERT_STR_EQ(msg_array[1].message, "Second message", "Second message content");
    ASSERT_EQ(msg_array[2].status, 0, "Third message should be empty");
}

/* Test 5: Sender name length validation */
void test_sender_name_truncation(void) {
    printf("\n=== Test 5: Sender Name Truncation ===\n");
    
    Message msg;
    memset(&msg, 0, sizeof(Message));
    
    char long_name[100];
    memset(long_name, 'X', 99);
    long_name[99] = '\0';
    
    message_init(&msg, long_name, "Test");
    
    ASSERT_EQ(strlen(msg.sender), MAX_SENDER_LEN - 1, 
              "Long sender name should be truncated");
    ASSERT_EQ(msg.sender[MAX_SENDER_LEN - 1], '\0', 
              "Sender should be null-terminated");
}

/* Test 6: Buffer overflow prevention */
void test_buffer_safety(void) {
    printf("\n=== Test 6: Buffer Overflow Prevention ===\n");
    
    Message msg;
    memset(&msg, 0xAA, sizeof(Message));  /* Fill with pattern to detect overflow */
    
    message_init(&msg, "User123", "Message123");
    
    /* Check that fields after message are not corrupted */
    ASSERT_EQ(msg.status, 1, "Status field should be set to 1");
    
    /* Check null terminators */
    ASSERT_EQ(msg.sender[MAX_SENDER_LEN - 1], '\0', 
              "Sender should have null terminator");
    ASSERT_EQ(msg.message[MAX_MESSAGE_LEN - 1], '\0', 
              "Message should have null terminator");
}

/* Test 7: Multiple messages in buffer */
void test_multiple_messages(void) {
    printf("\n=== Test 7: Multiple Messages in Buffer ===\n");
    
    char buffer[10 * sizeof(Message)];
    memset(buffer, 0, sizeof(buffer));
    
    Message *msg_array = (Message *)buffer;
    
    /* Fill buffer with messages */
    const char *users[] = {"User1", "User2", "User3"};
    const char *texts[] = {"Msg1", "Msg2", "Msg3"};
    
    for (int i = 0; i < 3; i++) {
        message_init(&msg_array[i], users[i], texts[i]);
    }
    
    /* Verify all messages */
    for (int i = 0; i < 3; i++) {
        ASSERT_STR_EQ(msg_array[i].sender, users[i], 
                      "Sender name matches");
        ASSERT_STR_EQ(msg_array[i].message, texts[i], 
                      "Message content matches");
    }
}

/* Test 8: Empty message handling */
void test_empty_message(void) {
    printf("\n=== Test 8: Empty Message Handling ===\n");
    
    Message msg;
    memset(&msg, 0, sizeof(Message));
    
    message_init(&msg, "User", "");
    
    ASSERT_EQ(strlen(msg.message), 0, "Empty message should have length 0");
    ASSERT_EQ(msg.status, 1, "Status should still be 1");
}

/* Test 9: NULL pointer handling */
void test_null_pointer_handling(void) {
    printf("\n=== Test 9: NULL Pointer Handling ===\n");
    
    Message msg;
    memset(&msg, 0, sizeof(Message));
    
    /* These should not crash */
    message_init(NULL, "User", "Message");
    message_init(&msg, NULL, "Message");
    message_init(&msg, "User", NULL);
    message_print(NULL);
    
    printf("PASS: NULL pointer handling does not crash\n");
    tests_passed++;
}

/* Test 10: Message status transitions */
void test_status_transitions(void) {
    printf("\n=== Test 10: Message Status Transitions ===\n");
    
    Message msg;
    memset(&msg, 0, sizeof(Message));
    
    ASSERT_EQ(msg.status, 0, "Initial status should be 0 (empty)");
    
    message_init(&msg, "User", "Message");
    ASSERT_EQ(msg.status, 1, "After init, status should be 1 (filled)");
    
    msg.status = 2;
    ASSERT_EQ(msg.status, 2, "Status can be changed to 2 (read)");
    
    msg.status = 0;
    ASSERT_EQ(msg.status, 0, "Status can be reset to 0 (empty)");
}

/* Main test function */
int main(void) {
    printf("========================================\n");
    printf("Shared Memory Chat - Unit Tests\n");
    printf("========================================\n");
    
    test_message_init();
    test_message_truncation();
    test_message_size();
    test_message_array();
    test_sender_name_truncation();
    test_buffer_safety();
    test_multiple_messages();
    test_empty_message();
    test_null_pointer_handling();
    test_status_transitions();
    
    printf("\n========================================\n");
    printf("Test Results: %d passed, %d failed\n", tests_passed, tests_failed);
    printf("========================================\n");
    
    return (tests_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
