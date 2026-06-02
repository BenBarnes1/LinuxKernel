#ifndef CHAT_UTILS_H
#define CHAT_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 4096
#define PORT 8080
#define BACKLOG 5
#define MAX_NAME_LEN 50

/* Structure to pass socket and name to thread */
typedef struct {
    int socket_fd;
    char name[MAX_NAME_LEN];
} thread_args_t;

/* Print colored text for chat output */
void print_info(const char *format, ...);
void print_error(const char *format, ...);
void print_message(const char *sender, const char *message);

/* Socket utilities */
int create_server_socket(int port);
int create_client_socket(const char *server_ip, int port);
int accept_client_connection(int server_socket);

/* String utilities */
void trim_newline(char *str);
int is_valid_ip(const char *ip_addr);

/* Cleanup functions */
void cleanup_socket(int *socket_fd);
void cleanup_thread(pthread_t *thread_id);

#endif
