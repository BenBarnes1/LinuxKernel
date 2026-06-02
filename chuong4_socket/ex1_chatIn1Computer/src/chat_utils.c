#include "chat_utils.h"
#include <string.h>
#include <ctype.h>

int remove_newline(char *str) {
    if (str == NULL) {
        return -1;
    }
    
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
        return 0;
    }
    return 0;
}

int validate_message(const char *message) {
    if (message == NULL) {
        return -1;
    }
    
    size_t len = strlen(message);
    
    // Check if message is empty or only whitespace
    int is_empty = 1;
    for (size_t i = 0; i < len; i++) {
        if (!isspace((unsigned char)message[i])) {
            is_empty = 0;
            break;
        }
    }
    
    if (is_empty) {
        return 0;  // Empty message
    }
    
    // Check if message is too long
    if (len > MAX_MESSAGE_LENGTH) {
        return -1;  // Message too long
    }
    
    return 1;  // Valid
}

int is_exit_command(const char *message) {
    if (message == NULL) {
        return 0;
    }
    
    // Create a copy to avoid modifying original
    char temp[MAX_MESSAGE_LENGTH + 1];
    strncpy(temp, message, MAX_MESSAGE_LENGTH);
    temp[MAX_MESSAGE_LENGTH] = '\0';
    
    // Remove trailing newline
    remove_newline(temp);
    
    // Compare with "exit" (case-insensitive)
    if (strcasecmp(temp, "exit") == 0) {
        return 1;
    }
    
    return 0;
}

char* trim_whitespace(char *str) {
    if (str == NULL) {
        return NULL;
    }
    
    // Trim leading whitespace
    while (*str && isspace((unsigned char)*str)) {
        str++;
    }
    
    // Trim trailing whitespace
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) {
        *end = '\0';
        end--;
    }
    
    return str;
}
