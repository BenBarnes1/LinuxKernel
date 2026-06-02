#ifndef CHAT_UTILS_H
#define CHAT_UTILS_H

#include <stddef.h>

// Maximum message length
#define MAX_MESSAGE_LENGTH 1024

// Maximum buffer size for socket communication
#define MAX_BUFFER_SIZE (MAX_MESSAGE_LENGTH + 1)

// Port number
#define PORT 8080

// Server IP address
#define SERVER_IP "127.0.0.1"

/**
 * Remove trailing newline character from string
 * @param str: Input string
 * @return: 0 if successful, -1 if failed
 */
int remove_newline(char *str);

/**
 * Validate message length
 * @param message: Input message
 * @return: 1 if valid, 0 if empty, -1 if too long
 */
int validate_message(const char *message);

/**
 * Check if message is "exit" command
 * @param message: Input message
 * @return: 1 if yes, 0 if no
 */
int is_exit_command(const char *message);

/**
 * Trim whitespace from string
 * @param str: Input string
 * @return: Pointer to trimmed string
 */
char* trim_whitespace(char *str);

#endif
